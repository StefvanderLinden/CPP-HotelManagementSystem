#pragma once
#include <chrono>

struct RestaurantReservation {

    long id;
    std::string name;
    std::string diet;
    std::string comments;
    bool isHotelGuest;
    int numberOfGuests;

    std::chrono::hh_mm_ss<std::chrono::minutes> startTime;
    std::chrono::hh_mm_ss<std::chrono::minutes> endTime;
    std::chrono::year_month_day date;

    std::vector<int> tableList;
};