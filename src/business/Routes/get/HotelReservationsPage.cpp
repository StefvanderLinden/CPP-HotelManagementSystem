#include "business/routes/get/HotelReservationsPage.h"

RouteType HotelReservationsPage::getRouteType()
{
    return RouteType::GET;
}

std::string HotelReservationsPage::getPath()
{
    return "/hotel/reservations";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelReservationsPage::getHandler()
{
    return [](const httplib::Request& req, httplib::Response& res) {
        // Http request handling
        res.set_content("Reservations", "text/html");
    };
}
