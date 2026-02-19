#pragma once
#include <string>
#include <ctime>
#include <sstream>
#include <iomanip>

inline std::string now_timestamp() {
  std::time_t t = std::time(nullptr);
  std::tm lt{};
#ifdef _WIN32
  localtime_s(&lt, &t);
#else
  localtime_r(&t, &lt);
#endif
  char buf[32];
  std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", &lt);
  return std::string(buf);
}

inline std::string today_date() {
  std::time_t t = std::time(nullptr);
  std::tm lt{};
#ifdef _WIN32
  localtime_s(&lt, &t);
#else
  localtime_r(&t, &lt);
#endif
  char buf[16];
  std::strftime(buf, sizeof(buf), "%Y-%m-%d", &lt);
  return std::string(buf);
}

inline std::string date_part(const std::string& ts) {
  if (ts.size() >= 10) return ts.substr(0, 10);
  return ts;
}

inline std::string date_minus_days(const std::string& yyyy_mm_dd, int days_back) {
  std::tm tm{};
  std::istringstream ss(yyyy_mm_dd);
  ss >> std::get_time(&tm, "%Y-%m-%d");
  if (ss.fail()) return yyyy_mm_dd;

  tm.tm_hour = 12; // avoid DST edge cases
  std::time_t t = std::mktime(&tm);
  t -= static_cast<std::time_t>(days_back) * 24 * 60 * 60;

  std::tm out{};
#ifdef _WIN32
  localtime_s(&out, &t);
#else
  localtime_r(&t, &out);
#endif

  char buf[16];
  std::strftime(buf, sizeof(buf), "%Y-%m-%d", &out);
  return std::string(buf);
}

inline double hour_mapped_24_to_30(const std::string& timestamp) {
  // expects "YYYY-MM-DD HH:MM"
  if (timestamp.size() < 16) return -1.0;

  int hour = std::stoi(timestamp.substr(11, 2));
  int minute = std::stoi(timestamp.substr(14, 2));

  double h = hour + minute / 60.0;

  if (h < 6.0) {
    return h + 24.0; // map 0-6 to 24-30
  }
  return h;
}

