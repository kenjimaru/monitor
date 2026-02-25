#include "core/storage.hpp"
#include "core/time.hpp"
#include "core/ScoreConfig.hpp"
#include "core/scoring.hpp"
#include "core/WeekScoring.hpp"
#include "core/Grading.hpp"
#include "core/eventType.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <optional>
#include <sstream>
#include <algorithm>

static void usage() {
  std::cout
    << "discipline — habit / discipline monitor\n\n"
    << "Usage:\n"
    << "  discipline help\n"
    << "  discipline add <TYPE> [OPTIONS]\n"
    << "  discipline today\n"
    << "  discipline week\n"
    << "  discipline events [--n N] [--date YYYY-MM-DD]\n"
    << "  discipline remove-date YYYY-MM-DD\n\n"
    << "Event types:\n"
    << "  lecture, tutorial, study, deep-study, shallow-study, scrolling\n"
    << "  gaming-solo, gaming-together\n"
    << "  water-campus, water-dorm\n"
    << "  reading, gym, shower, laundry, bed, wake\n"
    << "  one-time\n\n"
    << "Examples (recommended syntax):\n"
    << "  discipline add lecture --course PA1\n"
    << "  discipline add study --minutes 90 --course PA1 --note \"HW 3\"\n"
    << "  discipline add gaming-solo --minutes 45 --note \"HSR\"\n"
    << "  discipline add water-campus --ml 600\n"
    << "  discipline add shower\n"
    << "  discipline add laundry --note \"bed sheets\"\n"
    << "  discipline add one-time --id refund --amount 12.5 --name \"Refund\" --note \"O2 top-up\"\n\n"
    << "Legacy syntax (still supported):\n"
    << "  discipline add lecture <COURSE>\n"
    << "  discipline add tutorial <COURSE>\n"
    << "  discipline add study <MINUTES> [COURSE] [NOTE]\n"
    << "  discipline add gaming solo|together <MINUTES> [NOTE]\n"
    << "  discipline add water campus|dorm <ML> [NOTE]\n";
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

static std::optional<std::string> get_flag(int argc, char** argv, const std::string& name) {
  for (int i = 0; i < argc; i++) {
    if (std::string(argv[i]) == name) {
      if (i + 1 < argc) return std::string(argv[i + 1]);
      return std::nullopt;
    }
  }
  return std::nullopt;
}

static bool has_flag(int argc, char** argv, const std::string& name) {
  for (int i = 0; i < argc; i++) if (std::string(argv[i]) == name) return true;
  return false;
}

static std::string normalize_type(std::string s) {
  // allow "deep-study" (cli) -> DEEP_STUDY (event type)
  for (char& c : s) if (c == '-') c = '_';
  // allow shorthand
  if (s == "water_campus") return "WATER_CAMPUS";
  if (s == "water_dorm") return "WATER_DORM";
  if (s == "gaming_solo") return "GAMING_SOLO";
  if (s == "gaming_together") return "GAMING_TOGETHER";
  if (s == "deep_study") return "DEEP_STUDY";
  if (s == "shallow_study") return "SHALLOW_STUDY";
  // common ones
  if (s == "lecture") return "LECTURE";
  if (s == "tutorial") return "TUTORIAL";
  if (s == "study") return "STUDY";
  if (s == "scrolling") return "SCROLLING";
  if (s == "reading") return "READING";
  if (s == "gym") return "GYM";
  if (s == "bed") return "BED_IN";
  if (s == "wake") return "WAKE";
  if (s == "one_time") return "ONE_TIME";
  if (s == "one-time") return "ONE_TIME";
  if (s == "shower") return "SHOWER";
  if (s == "laundry") return "LAUNDRY";
  return s;
}

static void print_kv(const std::string& k, const std::string& v, int w = 18) {
  std::cout << std::left << std::setw(w) << (k + ":") << v << "\n";
}

int main(int argc, char** argv) {
  Storage db("events.log");
  ScoreConfig cfg;

  if (argc < 2) { usage(); return 0; }

  std::string cmd = argv[1];

  if (cmd == "help" || cmd == "--help" || cmd == "-h") {
    usage();
    return 0;
  }

  if (cmd == "add") {
    if (argc < 3) { usage(); return 1; }

    event e;
    e.timestamp = now_timestamp();

    std::string kind = argv[2];

    // =============================
    // New "flag" syntax (recommended)
    // discipline add <TYPE> [--minutes N] [--ml N] [--course X] [--note ...]
    // =============================
    if (has_flag(argc, argv, "--course") || has_flag(argc, argv, "--minutes") ||
        has_flag(argc, argv, "--ml") || has_flag(argc, argv, "--note") ||
        kind == "shower" || kind == "laundry" || kind == "reading" ||
        kind == "scrolling" || kind == "deep-study" || kind == "shallow-study" ||
        kind == "gaming-solo" || kind == "gaming-together" ||
        kind == "water-campus" || kind == "water-dorm" ||
        kind == "one-time") {

      const std::string normalized = normalize_type(kind);
      auto t = parse_event_type(normalized);
      if (!t) {
        std::cerr << "Unknown event type: " << kind << "\\n\\n";
        usage();
        return 1;
      }

      e.type = *t;

      if (auto v = get_flag(argc, argv, "--minutes")) {
        e.minutes = to_int_or_fail(v->c_str(), "minutes");
      }
      if (auto v = get_flag(argc, argv, "--ml")) {
        e.ml = to_int_or_fail(v->c_str(), "ml");
      }
      if (auto v = get_flag(argc, argv, "--course")) {
        e.course = *v;
      }
      if (auto v = get_flag(argc, argv, "--id")) {
        e.one_time_id = *v;
      }
      if (auto v = get_flag(argc, argv, "--name")) {
        e.one_time_name = *v;
      }
      if (auto v = get_flag(argc, argv, "--amount")) {
        try { e.one_time_amount = std::stod(*v); }
        catch (...) { std::cerr << "Invalid amount: " << *v << "\\n"; return 1; }
      }

      // note: allow both --note and any trailing args after it (for convenience)
      if (auto v = get_flag(argc, argv, "--note")) {
        // If user wrote: --note some words ... we want everything after --note.
        for (int i = 0; i < argc; i++) {
          if (std::string(argv[i]) == "--note") {
            e.note = (i + 1 < argc) ? join_args(argc, argv, i + 1) : "";
            break;
          }
        }
      }

      if (e.type == eventType::one_time) {
        if (e.one_time_id.empty() || e.one_time_name.empty()) {
          std::cerr << "one-time requires --id and --name (and usually --amount).\\n";
          return 1;
        }
        // Keep legacy storage field name for justification
        e.justification = e.note;

        auto existing = db.load_all();
        for (const auto& ev : existing) {
          if (ev.type == eventType::one_time && ev.one_time_id == e.one_time_id) {
            std::cerr << "One-time event already logged (id: " << e.one_time_id << ").\\n";
            return 1;
          }
        }
      }

      db.append(e);
      std::cout << "Added " << to_string(e.type) << " @ " << e.timestamp;
      if (!e.course.empty()) std::cout << " | course=" << e.course;
      if (e.minutes) std::cout << " | minutes=" << e.minutes;
      if (e.ml) std::cout << " | ml=" << e.ml;
      if (!e.note.empty()) std::cout << " | note=" << e.note;
      std::cout << "\\n";
      return 0;
    }

    if (kind == "gym") {
      e.type = eventType::gym;
      e.note = (argc >= 4) ? join_args(argc, argv, 3) : "";
      db.append(e);
      std::cout << "Added gym @ " << e.timestamp << "\n";
      return 0;
    }

    if (kind == "shower") {
      e.type = eventType::shower;
      e.note = (argc >= 4) ? join_args(argc, argv, 3) : "";
      db.append(e);
      std::cout << "Added shower @ " << e.timestamp << "\n";
      return 0;
    }

    if (kind == "laundry") {
      e.type = eventType::laundry;
      e.note = (argc >= 4) ? join_args(argc, argv, 3) : "";
      db.append(e);
      std::cout << "Added laundry @ " << e.timestamp << "\n";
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

    std::cout << "Date:  " << res.date << "\n";
    std::cout << "Score: " << std::fixed << std::setprecision(2) << res.score << "\n";
    std::cout << "Grade: " << grade_for(res.study_minutes, res.gaming_solo_minutes, res.gaming_together_minutes) << "\n";
    std::cout << "State: " << res.verdict << " | momentum " << res.daily_momentum << "/12\n\n";

    print_kv("Study", std::to_string(res.study_minutes) + " min");
    print_kv("Deep study bonus", res.first_deep_before_9 ? "yes" : "no");
    print_kv("Gaming solo", std::to_string(res.gaming_solo_minutes) + " min");
    print_kv("Gaming together", std::to_string(res.gaming_together_minutes) + " min");
    print_kv("Scrolling", std::to_string(res.scrolling_minutes) + " min");
    print_kv("Reading", std::to_string(res.reading_minutes) + " min");
    print_kv("Water (campus)", std::to_string(res.water_campus_count) + " logs");
    print_kv("Water (dorm)", std::to_string(res.water_dorm_count) + " logs");
    print_kv("Shower", std::to_string(res.shower_count));
    print_kv("Laundry", std::to_string(res.laundry_count));
    print_kv("Gym", std::to_string(res.gym_sessions));

    if (res.has_bedtime) {
      std::ostringstream ss;
      ss << std::fixed << std::setprecision(1) << res.bed_hour_mapped;
      print_kv("Bedtime logged", "yes (mapped hour " + ss.str() + ")");
    } else {
      print_kv("Bedtime logged", "no");
    }

    std::cout << "\nLectures (" << res.lectures.size() << "): ";
    for (auto& c : res.lectures) std::cout << c << " ";
    std::cout << "\nTutorials (" << res.tutorials.size() << "): ";
    for (auto& c : res.tutorials) std::cout << c << " ";
    std::cout << "\n\n";

    return 0;
  }

  if (cmd == "events") {
    auto events = db.load_all();
    int n = 20;
    if (auto v = get_flag(argc, argv, "--n")) n = std::max(1, to_int_or_fail(v->c_str(), "n"));
    std::string date = today_date();
    if (auto v = get_flag(argc, argv, "--date")) date = *v;

    std::cout << "Events for " << date << " (latest first)\n\n";
    int shown = 0;
    for (auto it = events.rbegin(); it != events.rend() && shown < n; ++it) {
      if (date_part(it->timestamp) != date) continue;
      std::cout << it->timestamp << " | " << to_string(it->type);
      if (!it->course.empty()) std::cout << " | course=" << it->course;
      if (it->minutes) std::cout << " | minutes=" << it->minutes;
      if (it->ml) std::cout << " | ml=" << it->ml;
      if (!it->note.empty()) std::cout << " | note=" << it->note;
      if (it->type == eventType::one_time) {
        std::cout << " | id=" << it->one_time_id << " | amount=" << it->one_time_amount;
      }
      std::cout << "\n";
      shown++;
    }
    if (shown == 0) std::cout << "(no events)\n";
    return 0;
  }

  if (cmd == "remove-date") {
    if (argc < 3) { std::cerr << "Usage: discipline remove-date YYYY-MM-DD\n"; return 1; }
    db.remove_date(argv[2]);
    std::cout << "Removed all events on " << argv[2] << "\n";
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
