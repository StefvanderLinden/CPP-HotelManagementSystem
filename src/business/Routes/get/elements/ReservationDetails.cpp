#include "business/Routes/get/elements/ReservationDetails.h"

RouteType ReservationDetails::getRouteType() { return RouteType::GET; }

std::string ReservationDetails::getPath() { return "/hotel/elements/details"; }

std::function<void(const httplib::Request &, httplib::Response &)>
ReservationDetails::getHandler() {
  return [&](const httplib::Request &req, httplib::Response &res) {
    
  };
}