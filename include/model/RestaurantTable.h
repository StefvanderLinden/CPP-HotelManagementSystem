#pragma once

#include "external/json.hpp"
#include <string>

struct RestaurantTable {

    int tableNum;
    int seatNum;
    std::string comments;

};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
        RestaurantTable, 
        tableNum, 
        seatNum,
        comments
    )
