#pragma once
#include "json.hpp"
#include <string>
#include "model/HotelReservation.h"
#include "model/RestaurantReservation.h"
#include "model/Guest.h"

using json = nlohmann::json;

namespace MolvenoUtil {
    json readJSONData(const std::string &filePath);
    void writeJSONData(const std::string &filePath, const json &JSONData);
    json hotelReservationToJSON(const HotelReservation &reservation);
    json restaurantReservationToJSON(const RestaurantReservation &reservation);
    json guestToJSON(const Guest &guest);
}