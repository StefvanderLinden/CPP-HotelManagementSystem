#include "business/routes/get/elements/HotelRoomsSelection.h"

RouteType HotelRoomsSelection::getRouteType()
{
    return RouteType::GET;
}

std::string HotelRoomsSelection::getPath()
{
    return "/hotel/make_reservation/hotelrooms_table";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelRoomsSelection::getHandler()
{
    return [](const auto& req, auto& res) {
        // Http request handling
        
        // get startDate and endDate from path parameters

        // get HotelRooms list with availability on those dates

        // convert that list into a table

        // add that table to body response
    };
}
