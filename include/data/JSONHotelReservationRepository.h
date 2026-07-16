#pragma once
#include "IHotelReservationRepository.h"

class JSONHotelReservationRepository : public IHotelReservationRepository {
public:
    void save(const HotelReservation& reservation) override;
    std::vector<HotelReservation> findAll() override;
    HotelReservation findByBookingNumber(long bookingNumber) override;
    void update(const HotelReservation& reservation) override;
    void remove(long bookingNumber) override;
};