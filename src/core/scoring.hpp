#pragma once
#include "event.hpp"
#include "ScoreConfig.hpp"
#include <vector>
#include <string>

struct TodayResult {
  std::string date;
  double score = 0.0;

  // attendance (counted once per course per day)
  std::vector<std::string> lectures;
  std::vector<std::string> tutorials;

  // timed aggregates
  int study_minutes = 0;
  int shallow_minutes = 0;
  int gaming_solo_minutes = 0;
  int gaming_together_minutes = 0;
  int scrolling_minutes = 0;

  // water raw counts (for display)
  int water_campus_count = 0;
  int water_dorm_count = 0;

  int reading_minutes = 0;

  // chores
  int shower_count = 0;
  int laundry_count = 0;

  // sleep
  bool has_bedtime = false;
  double bed_hour_mapped = -1.0;  // 21..30 mapping
  bool bedtime_after_230 = false;
  bool missing_bed_penalty = false;

  // first deep study
  bool first_deep_before_9 = false;

  // verdict + momentum
  std::string verdict;
  int daily_momentum = 0;

  // gym sessions (for display)
  int gym_sessions = 0;
};

TodayResult compute_day(const std::vector<event>& events,
                        const std::string& date,
                        const ScoreConfig& cfg);

