#pragma once
#include <chrono>
#include <unordered_map>
#include <vector>

class RestaurantService {
    public:
        std::vector<int> getAvailableRestaurantInsideTablesDuring(std::chrono::year_month_day date, std::chrono::hh_mm_ss<std::chrono::minutes> startTime, std::chrono::hh_mm_ss<std::chrono::minutes> endTime, int reservationToExclude);
        std::vector<int> getAvailableRestaurantOutsideTablesDuring(std::chrono::year_month_day date, std::chrono::hh_mm_ss<std::chrono::minutes> startTime, std::chrono::hh_mm_ss<std::chrono::minutes> endTime, int reservationToExclude);
        std::string getHtmlTableFromInsideTables(std::vector<int> tables);
        std::string getHtmlTableFromOutsideTables(std::vector<int> tables);
};