#pragma once
#include <string>
#include <chrono>

namespace TimeUtil {
    std::string getCurrentTimeStamp();
    std::chrono::year_month_day getCurrentDate();
}