#pragma once
#include "eventType.hpp"
#include <string>

struct event {
    eventType type{};
    std::string timestamp;   // "YYYY-MM-DD HH:MM"

    int minutes = 0;         // for STUDY/GAMING_*
    int ml = 0;              // for WATER_*
    std::string course;      // for LECTURE/TUTORIAL (optional for study)
    std::string note;        // optional
    // one-time event fields
    std::string one_time_id;
    std::string one_time_name;
    double one_time_amount = 0.0;
    std::string justification;

};
