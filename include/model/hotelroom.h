#include <iostream>
#include <string>
#include "roomEnums.h"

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

    std::vector<std::string> bedList;

    std::string comments;

};