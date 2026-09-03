#include <chrono>
#include <sstream>
#include "util/FormatUtil.h"

std::chrono::year_month_day MolvenoUtil::stringToYearMonthDay(std::string dateString) {
    std::istringstream ss (dateString);

    std::chrono::year_month_day ymd;

    if (std::chrono::from_stream(ss, "%F", ymd) && ymd.ok()) {
        return ymd;
    }
    return {};
}

std::chrono::hh_mm_ss<std::chrono::minutes> MolvenoUtil::stringToHourMinute(std::string timeString) {
    std::istringstream ss (timeString);

    std::chrono::minutes minutesTime;

    if (std::chrono::from_stream(ss, "%R", minutesTime)) {
        std::chrono::hh_mm_ss<std::chrono::minutes> time{minutesTime};
        return time;
    }
    return {};
}