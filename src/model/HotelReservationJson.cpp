#include "HotelReservationJson.h"

HotelReservation HotelReservationJson::JSONToHotelReservation(std::string)
{
    

    HotelReservation newReservation{
        .bookingNumber = 0, 
        .numberOfGuests = 0, 
        .isPaid = false, 
        .hasBreakfast = false,
        .totalPrice = 0.0, 

        .paymentMethod = PaymentMethod::UNKNOWN, 
        .startDate = std::chrono::year_month_day
        .endDate = 

        .contact = 

        .roomList = 
        
        .comments = 
    };
    
    
    return newReservation();
}