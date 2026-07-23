#pragma once
#include "model/HotelRoom.h"
#include <vector>

class HotelService {
    public:
        std::vector<HotelRoom> getFreeHotelRoomsDuring();
};