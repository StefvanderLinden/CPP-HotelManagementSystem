#pragma once
#include "business/routes/IRoute.h"
#include "data/JSONRestaurantReservationRepository.h"
#include "model/RestaurantReservation.h"

class RestaurantReservationTable : public IRoute {
public:
  virtual RouteType getRouteType() override;
  virtual std::string getPath() override;
  virtual std::function<void(const httplib::Request &, httplib::Response &)>
  getHandler() override;
  std::string
  getTable(const std::unordered_map<long, RestaurantReservation> &restaurantReservations,
           int selected, const std::string& rowLinkPath, int sortColumn, bool ascending);
private:
    std::unordered_map<long, RestaurantReservation> filterReservations(
        std::string filter,
        std::unordered_map<long, RestaurantReservation> reservations);
};