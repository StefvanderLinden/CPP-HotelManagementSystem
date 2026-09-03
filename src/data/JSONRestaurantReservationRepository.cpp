#include "data/JSONRestaurantReservationRepository.h"
#include "model/RestaurantReservation.h"
#include "util/FormatUtil.h"
#include "util/JSONUtil.h"
#include <iostream>
#include <fstream>

using json = nlohmann::json;

JSONRestaurantReservationRepository::JSONRestaurantReservationRepository() 
    : _FILEPATH{"../assets/restaurant_reservations_repository.json"}
{
    if(!std::ifstream{_FILEPATH}){
    auto fileToMake = std::ofstream{_FILEPATH};
    fileToMake << "[\n \n]\n" << std::endl;
    fileToMake.close();
    }
}

json JSONRestaurantReservationRepository::reservationToJSON(const RestaurantReservation &reservation) {
    return json{
        {"id", reservation.id},
        {"name", reservation.name},
        {"diet", reservation.diet},
        {"comments", reservation.comments},
        {"hotelGuestId", reservation.HotelGuestId},
        {"numberOfGuests", reservation.numberOfGuests},
        {"startTime", std::format("{:%R}", reservation.startTime)},
        {"endTime", std::format("{:%R}", reservation.endTime)},
        {"date", std::format("{:%Y-%m-%d}", reservation.date)},
        {"tableList", reservation.tableList}};
}

RestaurantReservation JSONRestaurantReservationRepository::JSONToReservation(const json &reservationJSON) {
    return 
    {
        reservationJSON["id"].get<long>(),
        reservationJSON["name"].get<std::string>(),
        reservationJSON["diet"].get<std::string>(),
        reservationJSON["comments"].get<std::string>(),
        reservationJSON["hotelGuestId"].get<long>(),
        reservationJSON["numberOfGuests"].get<int>(),
        MolvenoUtil::stringToHourMinute(reservationJSON["startTime"].get<std::string>()),
        MolvenoUtil::stringToHourMinute(reservationJSON["endTime"].get<std::string>()),
        MolvenoUtil::stringToYearMonthDay(reservationJSON["date"].get<std::string>()),
        reservationJSON["tableList"].get<std::vector<int>>()
    };
}

void JSONRestaurantReservationRepository::save(const RestaurantReservation &reservation) {
    json reservationJSON = reservationToJSON(reservation);
    auto reservationData = MolvenoUtil::readJSONData(_FILEPATH);
    reservationData.emplace_back(reservationJSON);
    MolvenoUtil::writeJSONData(_FILEPATH, reservationData);
}

std::unordered_map<long, RestaurantReservation> JSONRestaurantReservationRepository::findAll() {
    std::unordered_map<long, RestaurantReservation> reservations;
    auto reservationData = MolvenoUtil::readJSONData(_FILEPATH);
    for (auto &reservationJSON : reservationData) {
        RestaurantReservation reservation = JSONToReservation(reservationJSON);
        reservations.insert({reservationJSON["id"].get<long>(), reservation});
    }

    return reservations;
}

RestaurantReservation JSONRestaurantReservationRepository::findById(long id) {
    auto reservationData = MolvenoUtil::readJSONData(_FILEPATH);

    for (auto &reservationJSON : reservationData) {
        if (id == reservationJSON["id"].get<long>()) {
            RestaurantReservation reservation = JSONToReservation(reservationJSON);
            return reservation;
        }
    }
    return RestaurantReservation{.id = -1};
}

void JSONRestaurantReservationRepository::update(const RestaurantReservation &reservation) {
    auto reservationData = MolvenoUtil::readJSONData(_FILEPATH);
    bool reservationFound = false;

    for (auto &reservationJSON : reservationData) {
        if (reservation.id == reservationJSON["id"].get<long>()) {
            reservationJSON = reservationToJSON(reservation);
            reservationFound = true;
            break;
        }
    }

    if (reservationFound) {
        MolvenoUtil::writeJSONData(_FILEPATH, reservationData);
    }
}

void JSONRestaurantReservationRepository::remove(long id) {
    auto reservationData = MolvenoUtil::readJSONData(_FILEPATH);
    auto iterator = reservationData.begin();
    bool reservationFound = false;

    for (auto &reservationJSON : reservationData) {
        auto otherId = reservationJSON["id"].get<long>();
        if (id == otherId) {
            reservationData.erase(iterator);
            reservationFound = true;
            break;
        }
        iterator++;
    }

    if (reservationFound) {
        MolvenoUtil::writeJSONData(_FILEPATH, reservationData);
    }
}

long JSONRestaurantReservationRepository::getNewId() {
    auto reservationData = MolvenoUtil::readJSONData(_FILEPATH);

    if (reservationData.size() < 1) {
        return 1;
    }

    auto lastReservation = reservationData.at(reservationData.size() - 1);
    return (long)lastReservation.at("id") + 1;
}