#include "scoring.hpp"
#include "time.hpp"
#include <unordered_set>
#include <algorithm>
#include <cmath>

static std::string key(eventType t, const std::string& course) {
  return to_string(t) + ":" + course;
}

// Smooth diminishing returns by liters.
// liters_before = total liters already counted today (for that source)
// delta_liters  = liters added by this event
static double water_gain(double points_per_liter, double a,
                         double liters_before, double delta_liters) {
  if (delta_liters <= 0.0) return 0.0;

  // If a <= 0, treat as linear (no diminishing)
  if (a <= 0.0) {
    return points_per_liter * delta_liters;
  }

  const double L0 = liters_before;
  const double L1 = liters_before + delta_liters;

  // points_per_liter * integral_{L0..L1} 1/(1 + a*x) dx
  // = points_per_liter * (1/a) * ln((1+a*L1)/(1+a*L0))
  return points_per_liter * (1.0 / a) * std::log((1.0 + a * L1) / (1.0 + a * L0));
}

static bool is_bedtime_for_day(const event& e,
                               const std::string& day,
                               const std::string& tomorrow) {
  if (e.type != eventType::bed_in) return false;

  const std::string d = date_part(e.timestamp);
  const double h = hour_mapped_24_to_30(e.timestamp);

  // Bedtime logged on the day itself (evening, etc.)
  if (d == day) return true;

  // Bedtime logged after midnight (00:00–06:00) belongs to previous day
  if (d == tomorrow && h >= 24.0 && h <= 30.0) return true;

  return false;
}

TodayResult compute_day(const std::vector<event>& events,
                        const std::string& date,
                        const ScoreConfig& cfg) {
  TodayResult r;
  r.date = date;

  std::unordered_set<std::string> seen_attendance; // (lecture/tutorial, course)

  const std::string today = today_date();
  const bool is_today = (date == today);
  const std::string tomorrow = date_minus_days(date, -1); // date + 1

  // Track liters per day per source for diminishing returns
  double campus_liters_so_far = 0.0;
  double dorm_liters_so_far = 0.0;
  double earliest_deep_hour = 100.0;

  bool shower_counted = false;
  bool laundry_counted = false;

  for (const auto& e : events) {
    const std::string d = date_part(e.timestamp);
    const bool belongs =
      (d == date) || is_bedtime_for_day(e, date, tomorrow);

    if (!belongs) continue;

    switch (e.type) {
      case eventType::lecture: {
        const std::string k = key(e.type, e.course);
        if (seen_attendance.contains(k)) break;
        seen_attendance.insert(k);
        r.score += cfg.lecture_points;
        r.lectures.push_back(e.course);
        break;
      }

      case eventType::tutorial: {
        const std::string k = key(e.type, e.course);
        if (seen_attendance.contains(k)) break;
        seen_attendance.insert(k);
        r.score += cfg.tutorial_points;
        r.tutorials.push_back(e.course);
        break;
      }

      case eventType::study:
        r.study_minutes += std::max(0, e.minutes);
        break;

      case eventType::deep_study: {
        r.study_minutes += std::max(0, e.minutes);

        double h = hour_mapped_24_to_30(e.timestamp);
        if (h >= 0 && h < earliest_deep_hour)
          earliest_deep_hour = h;

        break;
      }

      case eventType::shallow_study:
        r.shallow_minutes += std::max(0, e.minutes);
        break;

      case eventType::scrolling:
        r.scrolling_minutes += std::max(0, e.minutes);
        break;

      case eventType::gaming_solo:
        r.gaming_solo_minutes += std::max(0, e.minutes);
        break;

      case eventType::gaming_together:
        r.gaming_together_minutes += std::max(0, e.minutes);
        break;

      case eventType::water_campus: {
        r.water_campus_count++;
        const double delta_liters = std::max(0, e.ml) / 1000.0;
        r.score += water_gain(cfg.water_campus_points_per_liter,
                              cfg.water_campus_diminish_a,
                              campus_liters_so_far,
                              delta_liters);
        campus_liters_so_far += delta_liters;
        break;
      }

      case eventType::water_dorm: {
        r.water_dorm_count++;
        const double delta_liters = std::max(0, e.ml) / 1000.0;
        r.score += water_gain(cfg.water_dorm_points_per_liter,
                              cfg.water_dorm_diminish_a,
                              dorm_liters_so_far,
                              delta_liters);
        dorm_liters_so_far += delta_liters;
        break;
      }

      case eventType::reading:
        r.reading_minutes += std::max(0, e.minutes);
        break;

      case eventType::gym:
        r.gym_sessions += 1;
        break;

      case eventType::bed_in: {
        double h = hour_mapped_24_to_30(e.timestamp);
        if (h >= 0) {
          r.has_bedtime = true;
          r.bed_hour_mapped = h;
        }
        break;
      }

      case eventType::wake:
        break;

      case eventType::one_time: {
        r.score += e.one_time_amount;
        break;
      }

      case eventType::shower: {
        r.shower_count += 1;
        // Cap to 1/day to avoid point spam, but keep raw count for display.
        if (!shower_counted) {
          r.score += cfg.shower_points;
          shower_counted = true;
        }
        break;
      }

      case eventType::laundry: {
        r.laundry_count += 1;
        // Cap to 1/day to avoid point spam, but keep raw count for display.
        if (!laundry_counted) {
          r.score += cfg.laundry_points;
          laundry_counted = true;
        }
        break;
      }
    }
  }

  // timed scoring
  r.score += (r.study_minutes / 60.0) * cfg.study_points_per_hour;
  r.score += (r.gaming_solo_minutes / 60.0) * cfg.gaming_solo_points_per_hour;
  r.score += (r.gaming_together_minutes / 60.0) * cfg.gaming_together_points_per_hour;
  r.score += (r.reading_minutes / 60.0) * cfg.reading_points_per_hour;
  
  // Scrolling penalty (points per hour, can be negative)
  r.score += (r.scrolling_minutes / 60.0) * cfg.scrolling_points_per_hour;

  // Shallow study scoring
  r.score += (r.shallow_minutes / 60.0) * cfg.shallow_points_per_hour;

  // =========================
  // EARLY DEEP START BONUS
  // =========================
  if (earliest_deep_hour < 9.0) {
    r.first_deep_before_9 = true;
    r.score += 4;  // focus boost
  }

  // =========================
  // BEDTIME EFFECTS
  // =========================
  if (r.has_bedtime) {

    double h = r.bed_hour_mapped;

    // reward zone 21-22
    if (h >= 21.0 && h <= 22.0) {
      r.score += 12;
    }
    // slow decay 22-24
    else if (h > 22.0 && h <= 24.0) {
      double t = (h - 22.0) / 2.0; // 0..1
      r.score += 12 - t * 6;       // 12 -> 6
    }
    // faster decay 24-26
    else if (h > 24.0 && h <= 26.0) {
      double t = (h - 24.0) / 2.0;
      r.score += 6 - t * 6;        // 6 -> 0
    }
    // 26-26.5 no penalty
    else if (h > 26.0 && h <= 26.5) {
      // no change
    }
    // 26.5-27 normal penalty
    else if (h > 26.5 && h <= 27.0) {
      r.score -= 4;
      r.bedtime_after_230 = true;
    }
    // 27-30 heavy penalty
    else if (h > 27.0 && h <= 30.0) {
      double t = (h - 27.0) / 3.0;   // 0..1
      r.score -= 8 + t * 8;          // -8 -> -16
      r.bedtime_after_230 = true;
    }

  } else {
    // missing bedtime entirely
    // Don't penalize "today" for missing bedtime; the day isn't over yet.
    if (!is_today) {
      r.score -= 20;
      r.missing_bed_penalty = true;
    }
  }

  int procrast_minutes = r.gaming_solo_minutes + r.scrolling_minutes;

  if (r.study_minutes >= 120 &&
      r.study_minutes >= procrast_minutes &&
      !r.bedtime_after_230 &&
      !r.missing_bed_penalty) {
    r.verdict = "GREEN";
  }
  else if (r.study_minutes + r.reading_minutes + r.shallow_minutes >= 90) {
    r.verdict = "YELLOW";
  }
  else {
    r.verdict = "RED";
  }

  int base = 0;

  if (r.verdict == "GREEN") base = 10;
  else if (r.verdict == "YELLOW") base = 4;

  int modifier = std::clamp(static_cast<int>(r.score / 10.0), -2, 2);

  r.daily_momentum = std::clamp(base + modifier, 0, 12);

  // early deep bonus to momentum
  if (r.first_deep_before_9)
    r.daily_momentum = std::min(12, r.daily_momentum + 2);

  // hard gate
  if (r.missing_bed_penalty)
    r.daily_momentum = 0;

  return r;
}
