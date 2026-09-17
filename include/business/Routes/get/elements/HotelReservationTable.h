#pragma once
#include "business/routes/IRoute.h"
#include "data/JSONGuestRepository.h"
#include "data/JSONHotelReservationRepository.h"
#include "model/HotelReservation.h"

class HotelReservationTable : public IRoute {
public:
  virtual RouteType getRouteType() override;
  virtual std::string getPath() override;
  virtual std::function<void(const httplib::Request &, httplib::Response &)>
  getHandler() override;
  std::string
  getTable(const std::unordered_map<long, HotelReservation> &hotelReservations,
           int selected, const std::string& rowLinkPath, int sortColumn, bool ascending, std::chrono::year_month_day searchDate);
private:
  std::unique_ptr<IHotelReservationRepository> hotelReservationRepository =
      std::make_unique<JSONHotelReservationRepository>();
  std::unique_ptr<IGuestRepository> guestRepository =
      std::make_unique<JSONGuestRepository>();

  std::unordered_map<long, HotelReservation> filterReservations(
    std::string filter,
    std::unordered_map<long, HotelReservation> reservations);

  std::unordered_map<long, HotelReservation> filterByDate(std::chrono::year_month_day filter,
    std::unordered_map<long, HotelReservation> reservations);
};