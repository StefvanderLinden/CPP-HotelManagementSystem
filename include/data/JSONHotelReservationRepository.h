#pragma once
#include "IHotelReservationRepository.h"
#include <string>
#include "json.hpp"

using json = nlohmann::json;

class JSONHotelReservationRepository : public IHotelReservationRepository {
public:
    JSONHotelReservationRepository();
    void save(const HotelReservation &reservation) override;
    std::unordered_map<long, HotelReservation> findAll() override;
    HotelReservation findByBookingNumber(long bookingNumber) override;
    void update(const HotelReservation& reservation) override;
    void remove(long bookingNumber) override;
    long getNewBookingNumber() override;

private:
    const std::string _FILEPATH;
    json reservationToJSON(const HotelReservation &reservation);
    HotelReservation JSONToReservation(const json &reservationJSON);
};