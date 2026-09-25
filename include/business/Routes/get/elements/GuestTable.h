#pragma once
#include "business/routes/IRoute.h"
#include "data/JSONGuestRepository.h"
#include "model/Guest.h"

class GuestTable : public IRoute {
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)>
    getHandler() override;
    std::string
    getTable(const std::unordered_map<long, Guest> &guests,
             int selected, const std::string &rowLinkPath, int sortColumn, bool ascending);

private:
    std::unique_ptr<IGuestRepository> guestRepository =
        std::make_unique<JSONGuestRepository>();

    std::unordered_map<long, Guest> filterGuests(
        std::string filter,
        std::unordered_map<long, Guest> guests);
};