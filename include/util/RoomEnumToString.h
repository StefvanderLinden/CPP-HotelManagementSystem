#pragma once

#include <string>
#include "model/HotelRoom.h"

namespace RoomEnums {
    
    std::string getRoomStatusString(RoomStatus roomStatus);

    std::string getRoomTypeString(RoomType roomType);

    std::string getRoomViewString(RoomView roomView);
    
    std::string getBedTypeString(BedType bedType);

    std::string getBedTypeFromVector(std::vector<BedType> bedList);
}