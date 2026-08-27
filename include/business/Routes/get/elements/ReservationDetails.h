#pragma once
#include "business/routes/IRoute.h"
#include "model/HotelReservation.h"

#include "data/JSONGuestRepository.h"
#include "data/JSONHotelReservationRepository.h"
#include "data/JSONHotelRoomRepository.h"

class ReservationDetails : public IRoute
{
public:
    virtual RouteType getRouteType() override;
    virtual std::string getPath() override;
    virtual std::function<void(const httplib::Request &, httplib::Response &)> getHandler() override;
    std::string getDetails(HotelReservation reservation);
    std::string getRoomsTable(const std::vector<HotelRoom> &rooms);

    
  std::unique_ptr<IHotelReservationRepository> hotelReservationRepository =
      std::make_unique<JSONHotelReservationRepository>();
  std::unique_ptr<IGuestRepository> guestRepository =
      std::make_unique<JSONGuestRepository>();
  std::unique_ptr<IHotelRoomRepository> hotelRoomRepository =
      std::make_unique<JSONHotelRoomRepository>();
};