#pragma once
#include "business/routes/IRoute.h"

class RestaurantOutsideReservationsDayTable : public IRoute
{
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)> getHandler() override;
};