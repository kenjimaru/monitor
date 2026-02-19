#pragma once
#include <string>

inline std::string grade_for(int study_minutes, int gaming_solo_minutes, int gaming_together_minutes) {
  const int gaming_total = gaming_solo_minutes + gaming_together_minutes;

  if (study_minutes >= 180 && study_minutes >= gaming_total) return "GREEN";
  if (study_minutes >= 90) return "YELLOW";
  return "RED";
}
