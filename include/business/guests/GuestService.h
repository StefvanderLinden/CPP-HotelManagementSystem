#pragma once
#include <string>
#include "model/Guest.h"

class GuestService {
    public:
        std::string getComingReservations(long guestID);
};