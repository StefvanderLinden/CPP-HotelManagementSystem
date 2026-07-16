#pragma once
#include "business/routes/IRoute.h"
#include "model/HotelReservation.h"

class HotelReservationsPage : public IRoute
{
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)> getHandler() override;
    Guest henk = { 5, IDType::PASSPORT,"John", "Doe", "john.doe@example.com" };
    HotelRoom room1 = { 2};
    HotelRoom room2 = { 1};
    HotelReservation selected = {420, 3, true, true, 840.69, PaymentMethod::CREDIT};
};