#include "business/guests/GuestService.h"
#include "data/JSONGuestRepository.h"
#include "data/JSONHotelReservationRepository.h"
#include "util/TimeUtil.h"
#include "util/FormatUtil.h"

std::string GuestService::getComingReservations(long guestID) {
    std::string reservations = "";
    auto guest = JSONGuestRepository{}.findByGuestId(guestID);
    auto hotelReservations = JSONHotelReservationRepository{}.findAll();

    for (auto &[bookingNumber, reservation] : hotelReservations) {
        // check if guest id matches
        if (reservation.contactGuestID != guestID) 
            continue;
        
        // check if reservation is in the future
        if (reservation.startDate < TimeUtil::getCurrentDate()) 
            continue;

        // check if reservation is not over
        if (reservation.endDate < TimeUtil::getCurrentDate()) 
            continue;

        reservations += "<br>" + std::format("Hotelboeking nr. {}", bookingNumber);
    }
    
    return reservations;
}