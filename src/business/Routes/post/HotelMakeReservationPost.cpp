#include "business/routes/post/HotelMakeReservationPost.h"

RouteType HotelMakeReservationPost::getRouteType()
{
    return RouteType::POST;
}

std::string HotelMakeReservationPost::getPath()
{
    return "/post/hotel/make_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelMakeReservationPost::getHandler()
{
    return [](const httplib::Request& req, httplib::Response& res) {
        // Http request handling
    };
}