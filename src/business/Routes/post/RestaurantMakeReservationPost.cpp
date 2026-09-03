#include "business/routes/post/HotelMakeReservationPost.h"
#include "model/HotelReservationJson.h"
#include "data/JSONHotelReservationRepository.h"
#include "business/routes/post/RestaurantMakeReservationPost.h"

RouteType RestaurantMakeReservationPost::getRouteType()
{
    return RouteType::POST;
}

std::string RestaurantMakeReservationPost::getPath()
{
    return "/post/restaurant/make_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantMakeReservationPost::getHandler()
{
    return [](const httplib::Request &req, httplib::Response &res)
    {
        // Http request handling

        // JSON body
        std::string restaurantReservationJSON = req.body;

        std::cout << "Received restaurant reservation JSON: " << restaurantReservationJSON << std::endl;

        // turn JSON into RestaurantReservation Struct

        // Save the reservation
    };
}