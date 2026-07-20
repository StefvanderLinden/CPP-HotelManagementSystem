#pragma once

#include <string>
#include "RoomEnums.h"
#include <vector>

struct HotelRoom {

    int guestNum;
    double costPPPN;
    int roomNum;

    bool hasTV;
    bool hasMiniBar;
    bool hasSauna;
    bool hasChildBed;

    RoomStatus roomstatus;
    RoomType roomType;
    RoomView roomView;

    std::vector<BedType> bedList;

    std::string comments;

};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
        HotelRoom, 
        guestNum, 
        costPPPN,
        roomNum,
        hasTV, 
        hasMiniBar, 
        hasSauna, 
        hasChildBed, 
        roomstatus, 
        roomType, 
        roomView, 
        bedList, 
        comments
    )