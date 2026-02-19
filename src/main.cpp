#include "core/storage.hpp"
#include "core/time.hpp"
#include "core/ScoreConfig.hpp"
#include "core/scoring.hpp"
#include "core/WeekScoring.hpp"
#include "core/Grading.hpp"
#include <iostream>
#include <string>

static void usage() {
  std::cout
    << "Usage:\n"
    << "  discipline add lecture <COURSE>\n"
    << "  discipline add tutorial <COURSE>\n"
    << "  discipline add study <MINUTES> [COURSE] [NOTE]\n"
    << "  discipline add gaming solo <MINUTES> [NOTE]\n"
    << "  discipline add gaming together <MINUTES> [NOTE]\n"
    << "  discipline add gym [NOTE]\n"
    << "  discipline add water campus <ML> [NOTE]\n"
    << "  discipline add water dorm <ML> [NOTE]\n"
    << "  discipline add bed\n"
    << "  discipline add wake\n"
    << "  discipline add one <id> <amount> <name> <justification>\n"
    << "  discipline today\n"
    << "  discipline week\n";
}

static int to_int_or_fail(const char* s, const char* what) {
  try {
    size_t idx = 0;
    int v = std::stoi(s, &idx);
    if (idx != std::string(s).size()) throw std::runtime_error("bad int");
    return v;
  } catch (...) {
    std::cerr << "Invalid " << what << ": " << s << "\n";
    std::exit(1);
  }
}

static std::string join_args(int argc, char** argv, int start) {
  std::string out;
  for (int i = start; i < argc; i++) {
    if (i > start) out += " ";
    out += argv[i];
  }
  return out;
}

int main(int argc, char** argv) {
  Storage db("events.log");
  ScoreConfig cfg;

  if (argc < 2) { usage(); return 0; }

  std::string cmd = argv[1];

  if (cmd == "add") {
    if (argc < 3) { usage(); return 1; }

    event e;
    e.timestamp = now_timestamp();

    std::string kind = argv[2];

    if (kind == "gym") {
      e.type = eventType::gym;
      e.note = (argc >= 4) ? join_args(argc, argv, 3) : "";
      db.append(e);
      std::cout << "Added gym @ " << e.timestamp << "\n";
      return 0;
    }

    if (kind == "lecture" || kind == "tutorial") {
      if (argc < 4) { usage(); return 1; }
      std::string course = argv[3];
      e.course = course;
      e.type = (kind == "lecture") ? eventType::lecture : eventType::tutorial;
      db.append(e);
      std::cout << "Added " << kind << " for " << course << " @ " << e.timestamp << "\n";
      return 0;
    }

    if (kind == "study") {
      if (argc < 4) { usage(); return 1; }
      int minutes = to_int_or_fail(argv[3], "minutes");
      e.type = eventType::study;
      e.minutes = minutes;
      e.course = (argc >= 5) ? argv[4] : "";
      e.note = (argc >= 6) ? join_args(argc, argv, 5) : "";
      db.append(e);
      std::cout << "Added study " << minutes << " min @ " << e.timestamp << "\n";
      return 0;
    }

    if (kind == "gaming") {
      if (argc < 5) { usage(); return 1; }
      std::string mode = argv[3];
      int minutes = to_int_or_fail(argv[4], "minutes");
      e.minutes = minutes;

      if (mode == "solo") e.type = eventType::gaming_solo;
      else if (mode == "together") e.type = eventType::gaming_together;
      else { usage(); return 1; }

      e.note = (argc >= 6) ? join_args(argc, argv, 5) : "";
      db.append(e);
      std::cout << "Added gaming " << mode << " " << minutes << " min @ " << e.timestamp << "\n";
      return 0;
    }

    if (kind == "water") {
      if (argc < 5) { usage(); return 1; }
      std::string where = argv[3];
      int ml = to_int_or_fail(argv[4], "ml");
      e.ml = ml;

      if (where == "campus") e.type = eventType::water_campus;
      else if (where == "dorm") e.type = eventType::water_dorm;
      else { usage(); return 1; }

      e.note = (argc >= 6) ? join_args(argc, argv, 5) : "";
      db.append(e);
      std::cout << "Added water " << where << " " << ml << " ml @ " << e.timestamp << "\n";
      return 0;
    }

    if (kind == "one") {
      if (argc < 7) {
        std::cerr << "Usage: discipline add one <id> <amount> <name> <justification>\n";
        return 1;
      }

      e.type = eventType::one_time;
      e.one_time_id = argv[3];
      e.one_time_amount = std::stod(argv[4]);
      e.one_time_name = argv[5];
      e.justification = join_args(argc, argv, 6);

      auto existing = db.load_all();
      for (const auto& ev : existing) {
        if (ev.type == eventType::one_time &&
            ev.one_time_id == e.one_time_id) {
          std::cerr << "One-time event already logged.\n";
          return 1;
        }
      }

      db.append(e);
      std::cout << "One-time event logged.\n";
      return 0;
    }

    if (kind == "bed") {
      e.type = eventType::bed_in;
      db.append(e);
      std::cout << "Logged bedtime @ " << e.timestamp << "\n";
      return 0;
    }

    if (kind == "wake") {
      e.type = eventType::wake;
      db.append(e);
      std::cout << "Logged wake @ " << e.timestamp << "\n";
      return 0;
    }

    usage();
    return 1;
  }

  if (cmd == "today") {
    auto events = db.load_all();
    auto d = today_date();
    auto res = compute_day(events, d, cfg);

    std::cout << "Date: " << res.date << "\n";
    std::cout << "Score: " << res.score << "\n\n";

    std::cout << "Study: " << res.study_minutes << " min\n";
    std::cout << "Gaming solo: " << res.gaming_solo_minutes << " min\n";
    std::cout << "Gaming together: " << res.gaming_together_minutes << " min\n";
    std::cout << "Water campus: " << res.water_campus_count << "\n";
    std::cout << "Water dorm: " << res.water_dorm_count << "\n\n";
    std::cout << "Gym sessions: " << res.gym_sessions << "\n\n";

    std::cout << "Lectures counted (" << res.lectures.size() << "): ";
    for (auto& c : res.lectures) std::cout << c << " ";
    std::cout << "\n";

    std::cout << "Tutorials counted (" << res.tutorials.size() << "): ";
    for (auto& c : res.tutorials) std::cout << c << " ";
    
    std::cout << "Grade: " << grade_for(res.study_minutes, res.gaming_solo_minutes, res.gaming_together_minutes) << "\n";
    std::cout << "\n";

    return 0;
  }

  if (cmd == "week") {
  auto events = db.load_all();
  auto today = today_date();

  std::cout << "Last 7 days (including today)\n\n";

  double week_score = 0.0;
  int week_study = 0, week_solo = 0, week_together = 0;

  for (int back = 0; back < 7; back++) {
    auto d = date_minus_days(today, back);
    auto res = compute_day(events, d, cfg);

    const std::string grade = grade_for(res.study_minutes, res.gaming_solo_minutes, res.gaming_together_minutes);

    std::cout << d
              << " | Score " << res.score
              << " | " << grade
              << " | Study " << res.study_minutes << "m"
              << " | Game " << (res.gaming_solo_minutes + res.gaming_together_minutes) << "m"
              << " | Lec " << res.lectures.size()
              << " | Tut " << res.tutorials.size()
              << "\n";

    week_score += res.score;
    week_study += res.study_minutes;
    week_solo += res.gaming_solo_minutes;
    week_together += res.gaming_together_minutes;
  }

  auto weekRes = compute_week(events, today, cfg);
  week_score += weekRes.gym_bonus;

  std::cout << "\nWeekly totals:\n";
  std::cout << "Score (daily): " << (week_score - weekRes.gym_bonus) << "\n";
  std::cout << "\nGym (last 7 days): " << weekRes.gym_sessions
            << " | Weekly bonus: " << weekRes.gym_bonus
            << " (recommended " << cfg.gym_recommended_per_week << ")\n";
  std::cout << "Week score (incl. gym bonus): " << week_score << "\n";
  std::cout << "Study: " << week_study << " min\n";
  std::cout << "Gaming total: " << (week_solo + week_together) << " min\n";
  return 0;
}

  usage();
  return 1;
}
