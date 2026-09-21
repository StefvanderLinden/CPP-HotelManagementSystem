#pragma once
#include "business/routes/IRoute.h"
#include "data/JSONGuestRepository.h"
#include "data/JSONHotelReservationRepository.h"
#include "data/JSONHotelRoomRepository.h"
#include "model/HotelRoom.h"
#include <memory>

class HotelRoomsTable : public IRoute {
public:
  virtual RouteType getRouteType() override;
  virtual std::string getPath() override;
  virtual std::function<void(const httplib::Request &, httplib::Response &)>
  getHandler() override;
  std::string
  getTable(const std::unordered_map<int, HotelRoom> &hotelRooms,
           int selected, const std::string& rowLinkPath, int sortColumn, bool ascending);
private:
std::unique_ptr<IHotelRoomRepository> hotelRoomRepository =
      std::make_unique<JSONHotelRoomRepository>();
  std::unique_ptr<IHotelReservationRepository> hotelReservationRepository =
      std::make_unique<JSONHotelReservationRepository>();
  std::unique_ptr<IGuestRepository> guestRepository =
      std::make_unique<JSONGuestRepository>();

  std::unordered_map<int, HotelRoom> filterRooms(
    std::string filter,
    std::unordered_map<int, HotelRoom> rooms);
std::string toLower(std::string s);
};