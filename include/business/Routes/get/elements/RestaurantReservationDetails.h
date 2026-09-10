#pragma once
#include "business/routes/IRoute.h"

#include "data/JSONGuestRepository.h"
#include "data/JSONHotelReservationRepository.h"
#include "data/JSONHotelRoomRepository.h"

class RestaurantReservationDetails : public IRoute
{
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)> getHandler() override;
    std::string getDetails(int bookingNumber);
    std::string getTablesTable(const std::vector<HotelRoom> &rooms);
};