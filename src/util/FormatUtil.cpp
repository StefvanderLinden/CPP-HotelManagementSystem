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