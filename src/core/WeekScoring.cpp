#include "WeekScoring.hpp"
#include "time.hpp"
#include <algorithm>

static bool in_last_7_days(const std::string& end_date, const std::string& ts_date) {
  for (int back = 0; back < 7; back++) {
    if (ts_date == date_minus_days(end_date, back)) return true;
  }
  return false;
}

WeekResult compute_week(const std::vector<event>& events,
                        const std::string& end_date,
                        const ScoreConfig& cfg) {
  WeekResult r;
  r.end_date = end_date;

  for (const auto& e : events) {
    const std::string d = date_part(e.timestamp);
    if (!in_last_7_days(end_date, d)) continue;

    if (e.type == eventType::gym) {
      r.gym_sessions++;
    }
  }

  const int recommended = std::max(1, cfg.gym_recommended_per_week);

  if (r.gym_sessions >= cfg.gym_min_per_week) {
    const int used = std::min(r.gym_sessions, recommended);
    r.gym_bonus = cfg.gym_weekly_max_points
      * (static_cast<double>(used) / static_cast<double>(recommended));
  } else {
    r.gym_bonus = 0.0;
  }

  return r;
}
