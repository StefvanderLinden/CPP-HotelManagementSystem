#include <iostream>
#include "roomEnums.h"

struct HotelRoom {

    int guestNum;
    double costPPPN;

    bool hasTV;
    bool hasMiniBar;
    bool hasSauna;
    bool hasLakeView;
    bool hasChildBed;

    RoomStatus roomstatus;
    RoomType roomType;

};