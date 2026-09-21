#pragma once
#include "business/routes/IRoute.h"
#include "data/JSONGuestRepository.h"
#include "elements/GuestTable.h"
#include "elements/GuestDetails.h"
#include "model/Guest.h"
#include <memory>

class GuestOverviewPage : public IRoute {
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)>
    getHandler() override;

private:
    Guest selected;
    std::string getRoomsTable(const std::vector<Guest> &guests);

    GuestDetails details;
    GuestTable table;
    std::unique_ptr<IGuestRepository> guestRepository =
        std::make_unique<JSONGuestRepository>();
};
