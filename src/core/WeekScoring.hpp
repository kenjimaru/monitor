#pragma once
#include "Event.hpp"
#include "ScoreConfig.hpp"
#include <string>
#include <vector>

struct WeekResult {
  std::string end_date;   // today
  int gym_sessions = 0;   // in last 7 days
  double gym_bonus = 0.0; // computed weekly bonus
};

// rolling 7-day window: [end_date-6 .. end_date]
WeekResult compute_week(const std::vector<event>& events,
                        const std::string& end_date,
                        const ScoreConfig& cfg);
