#include "data/JSONHotelReservationRepository.h"
#include "model/HotelReservation.h"
#include "util/FormatUtil.h"
#include "util/JSONUtil.h"
#include <iostream>
#include <fstream>

using json = nlohmann::json;

JSONHotelReservationRepository::JSONHotelReservationRepository() 
    : _FILEPATH{"../assets/hotel_reservations_repository.json"}
{
    if(!std::ifstream{_FILEPATH}){
    auto fileToMake = std::ofstream{_FILEPATH};
    fileToMake << "[\n \n]\n" << std::endl;
    fileToMake.close();
    }
}

json JSONHotelReservationRepository::reservationToJSON(const HotelReservation &reservation) {
    return json{
        {"bookingNumber", reservation.bookingNumber},
        {"numberOfGuests", reservation.numberOfGuests},
        {"isPaid", reservation.isPaid},
        {"hasBreakfast", reservation.hasBreakfast},
        {"totalPrice", reservation.totalPrice},
        {"paymentMethod", reservation.paymentMethod},
        {"startDate", std::format("{:%Y-%m-%d}", reservation.startDate)},
        {"endDate", std::format("{:%Y-%m-%d}", reservation.endDate)},
        {"guestId", reservation.contactGuestID},
        {"roomList", reservation.roomList},
        {"comments", reservation.comments}};
}

HotelReservation JSONHotelReservationRepository::JSONToReservation(const json &reservationJSON) {
    return 
    {
        reservationJSON["bookingNumber"].get<long>(),
        reservationJSON["numberOfGuests"].get<int>(),
        reservationJSON["isPaid"].get<bool>(),
        reservationJSON["hasBreakfast"].get<bool>(),
        reservationJSON["totalPrice"].get<double>(),
        reservationJSON["paymentMethod"].get<PaymentMethod>(),
        MolvenoUtil::stringToYearMonthDay(reservationJSON["startDate"].get<std::string>()),
        MolvenoUtil::stringToYearMonthDay(reservationJSON["endDate"].get<std::string>()),
        reservationJSON["guestId"].get<long>(),
        reservationJSON["roomList"].get<std::vector<int>>(),
        reservationJSON["comments"].get<std::string>()
    };
}

void JSONHotelReservationRepository::save(const HotelReservation &reservation) {
    json reservationJSON = reservationToJSON(reservation);
    auto reservationData = MolvenoUtil::readJSONData(_FILEPATH);
    reservationData.emplace_back(reservationJSON);
    MolvenoUtil::writeJSONData(_FILEPATH, reservationData);
}

std::unordered_map<long, HotelReservation> JSONHotelReservationRepository::findAll() {
    std::unordered_map<long, HotelReservation> reservations;
    auto reservationData = MolvenoUtil::readJSONData(_FILEPATH);
    for (auto &reservationJSON : reservationData) {
        HotelReservation reservation = JSONToReservation(reservationJSON);
        reservations.insert({reservationJSON["bookingNumber"].get<long>(), reservation});
    }

    return reservations;
}

HotelReservation JSONHotelReservationRepository::findByBookingNumber(long bookingNumber) {
    auto reservationData = MolvenoUtil::readJSONData(_FILEPATH);

    for (auto &reservationJSON : reservationData) {
        if (bookingNumber == reservationJSON["bookingNumber"].get<long>()) {
            HotelReservation reservation = JSONToReservation(reservationJSON);
            return reservation;
        }
    }
    return HotelReservation{.bookingNumber = -1};
}

void JSONHotelReservationRepository::update(const HotelReservation &reservation) {
    auto reservationData = MolvenoUtil::readJSONData(_FILEPATH);
    bool reservationFound = false;

    for (auto &reservationJSON : reservationData) {
        if (reservation.bookingNumber == reservationJSON["bookingNumber"].get<long>()) {
            reservationJSON = reservationToJSON(reservation);
            reservationFound = true;
            break;
        }
    }

    if (reservationFound) {
        MolvenoUtil::writeJSONData(_FILEPATH, reservationData);
    }
}

void JSONHotelReservationRepository::remove(long bookingNumber) {
    auto reservationData = MolvenoUtil::readJSONData(_FILEPATH);
    auto iterator = reservationData.begin();
    bool reservationFound = false;

    for (auto &reservationJSON : reservationData) {
        auto id = reservationJSON["bookingNumber"].get<long>();
        if (bookingNumber == id) {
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

long JSONHotelReservationRepository::getNewBookingNumber() {
    auto reservationData = MolvenoUtil::readJSONData(_FILEPATH);

    if (reservationData.size() < 1) {
        return 1;
    }

    auto lastReservation = reservationData.at(reservationData.size() - 1);
    return (long)lastReservation.at("bookingNumber") + 1;
}