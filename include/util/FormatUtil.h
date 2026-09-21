#pragma once
#include <string>
#include <chrono>
#include <algorithm>

namespace MolvenoUtil {
    std::chrono::year_month_day stringToYearMonthDay(const std::string&);
    std::chrono::hh_mm_ss<std::chrono::minutes> stringToHourMinute(const std::string&);
    std::chrono::hh_mm_ss<std::chrono::minutes> addHoursToTimeLiteral(std::chrono::hh_mm_ss<std::chrono::minutes> time, double hours);
    std::string toLower(std::string s);
    double timeDifferenceInHours(std::chrono::hh_mm_ss<std::chrono::minutes> time1, std::chrono::hh_mm_ss<std::chrono::minutes> time2);
    std::string hh_mm_ssToString(std::chrono::hh_mm_ss<std::chrono::minutes> time);
}