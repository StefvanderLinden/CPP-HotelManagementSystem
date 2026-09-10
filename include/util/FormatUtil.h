#pragma once
#include <string>
#include <chrono>

namespace MolvenoUtil {
    std::chrono::year_month_day stringToYearMonthDay(const std::string&);
    std::chrono::hh_mm_ss<std::chrono::minutes> stringToHourMinute(const std::string&);
    std::string toLower(std::string s);
}