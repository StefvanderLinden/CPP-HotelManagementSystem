#pragma once
#include "model/HotelReservation.h"
#include <vector>

class IHotelReservationRepository {
public:
    virtual ~IHotelReservationRepository() = default;
    virtual void save(const HotelReservation& reservation) = 0;
    virtual std::vector<HotelReservation> findAll() = 0;
    virtual HotelReservation findByBookingNumber(long bookingNumber) = 0;
    virtual void update(const HotelReservation& reservation) = 0;
    virtual void remove(long bookingNumber) = 0;
};