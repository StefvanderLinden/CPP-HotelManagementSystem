#pragma once
#include <chrono>
#include "GuestEnums.h"
struct HotelReservation {

    long bookingNumber;
    int numberOfGuests;
    bool isPaid;
    bool hasBreakfast;
    double totalPrice;

    PaymentMethod paymentMethod;

    std::chrono::year_month_day startDate;
    std::chrono::year_month_day endDate;

    long contactGuestID;

    std::vector<int> roomList;

    std::string comments;
};