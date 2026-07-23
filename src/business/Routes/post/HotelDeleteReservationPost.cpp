#include "business/Routes/post/HotelDeleteReservationPost.h"

RouteType HotelDeleteReservationPost::getRouteType() {
    return RouteType::POST;
}

std::string HotelDeleteReservationPost::getPath() {
    return "/post/hotel/delete_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelDeleteReservationPost::getHandler() {
    
}