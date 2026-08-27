#pragma once
#include "business/Routes/get/elements/ReservationDetails.h"
#include "business/routes/IRoute.h"
#include "data/JSONGuestRepository.h"
#include "data/JSONHotelReservationRepository.h"
#include "data/JSONHotelRoomRepository.h"
#include "elements/ReservationTable.h"
#include "model/HotelReservation.h"
#include <memory>

class HotelReservationsPage : public IRoute {
public:
  virtual RouteType getRouteType() override;
  virtual std::string getPath() override;
  virtual std::function<void(const httplib::Request &, httplib::Response &)>
  getHandler() override;

private:
  HotelReservation selected;
  std::string getRoomsTable(const std::vector<HotelRoom> &rooms);

  ReservationDetails details;
  ReservationTable table;
  std::unique_ptr<IHotelReservationRepository> hotelReservationRepository =
      std::make_unique<JSONHotelReservationRepository>();
  std::unique_ptr<IGuestRepository> guestRepository =
      std::make_unique<JSONGuestRepository>();
  std::unique_ptr<IHotelRoomRepository> hotelRoomRepository =
      std::make_unique<JSONHotelRoomRepository>();
  
};
