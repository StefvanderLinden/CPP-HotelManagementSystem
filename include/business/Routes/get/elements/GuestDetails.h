#pragma once
#include "business/routes/IRoute.h"
#include "data/JSONGuestRepository.h"

class GuestDetails : public IRoute {
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)> getHandler() override;
    std::string getDetails(int guestID);

    std::unique_ptr<IGuestRepository> guestRepository = std::make_unique<JSONGuestRepository>();
};