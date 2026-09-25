#pragma once
#include "model/HotelRoom.h"
#include "model/HotelReservation.h"
#include <chrono>
#include <unordered_map>

class HotelService {
    public:
        std::unordered_map<int, HotelRoom> getAvailableHotelRoomsDuring(std::chrono::year_month_day startDate, std::chrono::year_month_day endDate, int reservationToExclude);
        std::string getHtmlTableFromHotelrooms(std::unordered_map<int, HotelRoom> hotelRooms);
        bool isValidReservation(const HotelReservation& reservation, std::string& invalidResOutputMessage, long reservationToExclude = -1);
    private:
        std::set<int> getUnavailableHotelRoomsDuring(std::chrono::year_month_day startDate, std::chrono::year_month_day endDate, long reservationToExclude);
};