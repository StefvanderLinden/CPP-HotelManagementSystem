#pragma once
#include "business/routes/IRoute.h"
#include "data/IHotelReservationRepository.h"
#include <string>

class HotelReservationsTableElement : public IRoute
{
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)> getHandler() override;
    std::string getTable();
private:
    IHotelReservationRepository *hotelReservationRepository;
    std::vector<HotelReservation*> hotelReservations;
};