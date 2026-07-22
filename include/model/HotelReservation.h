#pragma once

#include "Guest.h"
#include "HotelRoom.h"

#include <chrono>

struct HotelReservation {

    long bookingNumber;
    int numberOfGuests;
    bool isPaid;
    bool hasBreakfast;
    double totalPrice;

    PaymentMethod paymentMethod;

    std::chrono::year_month_day startDate;
    std::chrono::year_month_day endDate;

    Guest contact;

    std::vector<HotelRoom> roomList;

    std::string comments;
};