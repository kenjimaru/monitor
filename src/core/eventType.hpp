#pragma once
#include <string>
#include <optional>

enum class eventType {
    lecture,
    tutorial,
    study,
    deep_study,
    shallow_study,
    scrolling,
    gaming_solo,
    gaming_together,
    water_campus,
    water_dorm,
    reading,
    gym,
    bed_in,
    wake,
    one_time,
    shower,
    laundry,
};

inline std::string to_string(eventType t) {
    switch (t) {
        case eventType::lecture:         return "LECTURE";
        case eventType::tutorial:        return "TUTORIAL";
        case eventType::study:           return "STUDY";
        case eventType::deep_study:      return "DEEP_STUDY";
        case eventType::shallow_study:   return "SHALLOW_STUDY";
        case eventType::scrolling:       return "SCROLLING";
        case eventType::gaming_solo:     return "GAMING_SOLO";
        case eventType::gaming_together: return "GAMING_TOGETHER";
        case eventType::water_campus:    return "WATER_CAMPUS";
        case eventType::water_dorm:      return "WATER_DORM";
        case eventType::reading:         return "READING";
        case eventType::gym:             return "GYM";
        case eventType::bed_in:          return "BED_IN";
        case eventType::wake:            return "WAKE";
        case eventType::one_time:        return "ONE_TIME";
        case eventType::shower:          return "SHOWER";
        case eventType::laundry:         return "LAUNDRY";
    }
    return "UNKNOWN";
}

inline std::optional<eventType> parse_event_type(const std::string& s) {
    if (s == "LECTURE")         return eventType::lecture;
    if (s == "TUTORIAL")        return eventType::tutorial;
    if (s == "SHALLOW_STUDY")   return eventType::shallow_study;
    if (s == "SCROLLING")       return eventType::scrolling;
    if (s == "STUDY")           return eventType::study;
    if (s == "DEEP_STUDY")      return eventType::deep_study;
    if (s == "GAMING_SOLO")     return eventType::gaming_solo;
    if (s == "GAMING_TOGETHER") return eventType::gaming_together;
    if (s == "WATER_CAMPUS")    return eventType::water_campus;
    if (s == "WATER_DORM")      return eventType::water_dorm;
    if (s == "READING")         return eventType::reading;
    if (s == "GYM")             return eventType::gym;
    if (s == "BED_IN")          return eventType::bed_in;
    if (s == "WAKE")            return eventType::wake;
    if (s == "ONE_TIME")        return eventType::one_time;
    if (s == "SHOWER")          return eventType::shower;
    if (s == "LAUNDRY")         return eventType::laundry;
    return std::nullopt;
}
