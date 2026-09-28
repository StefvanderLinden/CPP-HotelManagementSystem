#include "util/TimeUtil.h"
#include <ctime>

std::string TimeUtil::getCurrentTimeStamp()
{
    std::time_t now = std::time(nullptr);
    char buf[20];
    // Formats time as: YYYY-MM-DD HH:MM:SS
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return std::string(buf);
}

std::chrono::year_month_day TimeUtil::getCurrentDate()
{
    return std::chrono::year_month_day{
        std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())
    };
}