#pragma once
#include "business/routes/IRoute.h"
#include "data/IHotelReservationRepository.h"
//#include "data/JSONHotelReservationRepository.h"

class HotelReservationsPage : public IRoute
{
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)> getHandler() override;
private:
    std::string getTable(const std::unordered_map<long, HotelReservation> &hotelReservations);

    std::unique_ptr<IHotelReservationRepository> hotelReservationRepository;
    HotelReservation selected;

    // = std::make_unique<JSONHotelReservationRepository>();
};