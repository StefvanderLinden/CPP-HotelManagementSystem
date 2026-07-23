#pragma once
#include "business/routes/IRoute.h"
#include "data/IGuestRepository.h"
#include "data/IHotelReservationRepository.h"
#include "data/JSONGuestRepository.h"
#include "data/JSONHotelReservationRepository.h"
#include <memory>

class HotelReservationsPage : public IRoute
{
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)> getHandler() override;
private:
    std::string getTable(const std::unordered_map<long, HotelReservation> &hotelReservations);

    std::unique_ptr<IHotelReservationRepository> hotelReservationRepository  = std::make_unique<JSONHotelReservationRepository>();
    std::unique_ptr<IGuestRepository> guestRepository = std::make_unique<JSONGuestRepository>();
    HotelReservation selected;
};