#pragma once
#include "json.hpp"
#include <string>
#include "model/HotelReservation.h"
#include "model/RestaurantReservation.h"

using json = nlohmann::json;

namespace MolvenoUtil {
    json readJSONData(const std::string &filePath);
    void writeJSONData(const std::string &filePath, const json &JSONData);
    json hotelReservationToJSON(const HotelReservation &reservation);
    json restaurantReservationToJSON(const RestaurantReservation &reservation);
}