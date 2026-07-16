#pragma once
#include "business/routes/IRoute.h"
#include "model/HotelReservation.h"

class HotelReservationsPage : public IRoute
{
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)> getHandler() override;
    HotelReservation* selected;

};