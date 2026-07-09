#include "business/routes/get/elements/HotelReservationsTableElement.h"

RouteType HotelReservationsTableElement::getRouteType()
{
    return RouteType::GET;
}

std::string HotelReservationsTableElement::getPath()
{
    return "/get_element/hotel_reservations_table";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelReservationsTableElement::getHandler()
{
    return [](const httplib::Request& req, httplib::Response& res) {
        // Http request handling
    };
}
