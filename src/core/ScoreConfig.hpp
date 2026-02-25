#pragma once

struct ScoreConfig {
  // attendance (per course per day)
  double lecture_points  = 7.0;
  double tutorial_points = 12.0;

  // timed
  double study_points_per_hour = 2.0;
  double gaming_solo_points_per_hour = -1.5;
  double gaming_together_points_per_hour = -0.75;

  // shallow / scrolling
  double shallow_points_per_hour = 1.0;
  double scrolling_points_per_hour = -5.0;

  // water (count-based, with caps)
  double water_campus_points_per_liter = 2.0;
  double water_campus_diminish_a = 0.7;
  double water_dorm_points_per_liter = 0.4;
  double water_dorm_diminish_a = 2.5;

  // gym (weekly)
  int gym_min_per_week = 1;
  int gym_recommended_per_week = 3;
  double gym_weekly_max_points = 18.0;

  double reading_points_per_hour = 1.2;

  // hygiene / chores (count-based, per event)
  // Intended: small positive reinforcement for baseline self-care.
  double shower_points = 2.0;
  double laundry_points = 3.0;
};
