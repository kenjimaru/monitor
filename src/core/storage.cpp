#include "storage.hpp"
#include "eventType.hpp"
#include "time.hpp"
#include <fstream>
#include <vector>
#include <string>

static std::vector<std::string> split_pipe(const std::string& line) {
  std::vector<std::string> out;
  std::string cur;
  for (char c : line) {
    if (c == '|') { out.push_back(cur); cur.clear(); }
    else cur.push_back(c);
  }
  out.push_back(cur);
  return out;
}

static int to_int_safe(const std::string& s, int fallback = 0) {
  try {
    size_t idx = 0;
    int v = std::stoi(s, &idx);
    if (idx != s.size()) return fallback;
    return v;
  } catch (...) {
    return fallback;
  }
}

Storage::Storage(std::string path) : path_(std::move(path)) {}

void Storage::append(const event& e) const {
  std::ofstream out(path_, std::ios::app);

  auto safe = [](std::string s) {
    for (char& c : s) if (c == '|') c = '/';
    return s;
  };

  out << to_string(e.type) << "|"
      << e.timestamp << "|"
      << e.minutes << "|"
      << e.ml << "|"
      << safe(e.course) << "|"
      << safe(e.note) << "|"
      << safe(e.one_time_name) << "|"
      << e.one_time_amount << "|"
      << safe(e.one_time_id) << "|"
      << safe(e.justification)
      << "\n";
}

std::vector<event> Storage::load_all() const {
  std::vector<event> events;
  std::ifstream in(path_);
  std::string line;

  while (std::getline(in, line)) {
    if (line.empty()) continue;
    auto parts = split_pipe(line);

    // Old format: TYPE|TIMESTAMP|COURSE
    // New format: TYPE|TIMESTAMP|MINUTES|ML|COURSE|NOTE
    // One-time format: TYPE|TIMESTAMP|MINUTES|ML|COURSE|NOTE|ONE_TIME_NAME|ONE_TIME_AMOUNT|ONE_TIME_ID|JUSTIFICATION
    if (!(parts.size() == 3 || parts.size() == 6 || parts.size() == 10)) continue;

    auto t = parse_event_type(parts[0]);
    if (!t) continue;

    event e;
    e.type = *t;
    e.timestamp = parts[1];

    if (parts.size() == 3) {
      e.course = parts[2];
    } else if (parts.size() == 6) {
      e.minutes = to_int_safe(parts[2], 0);
      e.ml = to_int_safe(parts[3], 0);
      e.course = parts[4];
      e.note = parts[5];
    } else if (parts.size() == 10) {
      e.minutes = to_int_safe(parts[2], 0);
      e.ml = to_int_safe(parts[3], 0);
      e.course = parts[4];
      e.note = parts[5];

      e.one_time_name = parts[6];
      try {
        e.one_time_amount = std::stod(parts[7]);
      } catch (...) {
        e.one_time_amount = 0.0;
      }
      e.one_time_id = parts[8];
      e.justification = parts[9];
    }

    events.push_back(std::move(e));
  }
  return events;
}

void Storage::remove_date(const std::string& date) const {
  auto events = load_all();
  
  std::ofstream out(path_, std::ios::trunc);
  
  auto safe = [](std::string s) {
    for (char& c : s) if (c == '|') c = '/';
    return s;
  };
  
  for (const auto& e : events) {
    if (date_part(e.timestamp) == date) continue;  // skip events from this date
    
    out << to_string(e.type) << "|"
        << e.timestamp << "|"
        << e.minutes << "|"
        << e.ml << "|"
        << safe(e.course) << "|"
        << safe(e.note) << "|"
        << safe(e.one_time_name) << "|"
        << e.one_time_amount << "|"
        << safe(e.one_time_id) << "|"
        << safe(e.justification)
        << "\n";
  }
}
