#pragma once
#include <string>
#include <chrono>

namespace MolvenoUtil {
    std::chrono::year_month_day stringToYearMonthDay(std::string);
    std::string formatDate(std::string);
}