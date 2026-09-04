#include "business/routes/post/RestaurantMakeReservationPost.h"
#include "model/RestaurantReservationJson.h"
#include "data/JSONRestaurantReservationRepository.h"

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

        // turn JSON into RestaurantReservation Struct
        RestaurantReservation restaurantReservation = RestaurantReservationJson::fromJSON(restaurantReservationJSON);

        // Save the reservation
        JSONRestaurantReservationRepository{}.save(restaurantReservation);

        std::cout << "Saved restaurant reservation: " << restaurantReservation.id << std::endl;
    };
}