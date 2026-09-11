#include <chrono>
#include <sstream>
#include "util/FormatUtil.h"

std::chrono::year_month_day MolvenoUtil::stringToYearMonthDay(const std::string& dateString) {
    std::istringstream ss (dateString);

    std::chrono::year_month_day ymd;

    if (std::chrono::from_stream(ss, "%F", ymd) && ymd.ok()) {
        return ymd;
    }
    return {};
}

std::chrono::hh_mm_ss<std::chrono::minutes> MolvenoUtil::stringToHourMinute(const std::string& timeString) {
    std::istringstream ss (timeString);

    std::chrono::minutes minutesTime;

    if (std::chrono::from_stream(ss, "%R", minutesTime)) {
        return std::chrono::hh_mm_ss<std::chrono::minutes>{minutesTime};
    }
    return {};
}

std::chrono::hh_mm_ss<std::chrono::minutes> MolvenoUtil::addHoursToTimeLiteral(
    std::chrono::hh_mm_ss<std::chrono::minutes> time, 
    double hours)
{
    std::chrono::duration<double, std::ratio<3600>> durationInHours{hours};

    std::chrono::hh_mm_ss<std::chrono::minutes> newTime{
        std::chrono::duration_cast<std::chrono::minutes>(time.to_duration() + durationInHours)
    };
    return newTime;
}
    
std::string MolvenoUtil::toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                 [](unsigned char c) { return std::tolower(c); });
    return s;
}
