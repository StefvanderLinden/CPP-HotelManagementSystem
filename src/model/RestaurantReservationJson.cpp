#include "model/RestaurantReservationJson.h"
#include "data/JSONRestaurantReservationRepository.h"
#include "util/formatUtil.h"
#include "json.hpp"

RestaurantReservation RestaurantReservationJson::fromJSON(std::string reservationString)
{

    nlohmann::json reservationJSON = nlohmann::json::parse(reservationString);

    auto selectedTime = MolvenoUtil::stringToHourMinute(reservationJSON.at("time").get<std::string>());

    std::chrono::duration<double, std::ratio<3600>> durationInHours{
        reservationJSON.at("duration").get<double>()
    };

    std::chrono::hh_mm_ss<std::chrono::minutes> endTime = MolvenoUtil::addHoursToTimeLiteral(selectedTime, reservationJSON.at("duration").get<double>());

    auto newReservation = RestaurantReservation{
        .id = reservationJSON.contains("bookingNumber") ? reservationJSON.at("bookingNumber").get<long>() : JSONRestaurantReservationRepository{}.getNewId(),
        .name = reservationJSON.at("name").get<std::string>(),
        .diet = reservationJSON.at("diet").get<std::string>(),
        .comments = reservationJSON.at("comment").get<std::string>(),
        .isHotelGuest = reservationJSON.at("isHotelGuest").get<bool>(),
        .numberOfGuests = reservationJSON.at("guestNum").get<int>(),
        .startTime = selectedTime,
        .endTime = endTime,
        .date = MolvenoUtil::stringToYearMonthDay(reservationJSON.at("date").get<std::string>()),
        .tableList = reservationJSON.at("tables").get<std::vector<int>>()};

    return newReservation;
}
