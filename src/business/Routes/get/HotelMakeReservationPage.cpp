#include "business/routes/get/HotelMakeReservationPage.h"

RouteType HotelMakeReservationPage::getRouteType()
{
    return RouteType::GET;
}

std::string HotelMakeReservationPage::getPath()
{
    return "/hotel/make_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelMakeReservationPage::getHandler()
{
    return [](const auto& req, auto& res) {
        // Http request handling
        res.set_content("Make Reservation", "text/html");
    };
}
