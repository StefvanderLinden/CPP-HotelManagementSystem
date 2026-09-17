#include "business/Routes/post/RestaurantEditReservationPost.h"
#include "model/RestaurantReservationJson.h"
#include "data/JSONRestaurantReservationRepository.h"

RouteType RestaurantEditReservationPost::getRouteType()
{
    return RouteType::POST;
}

std::string RestaurantEditReservationPost::getPath()
{
    return "/post/restaurant/edit_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantEditReservationPost::getHandler()
{
    return [](const httplib::Request& req, httplib::Response& res) {
        // Http request handling

        // JSON body
        std::string restaurantReservationJSON = req.body;

        // turn JSON into HotelReservation Struct
        RestaurantReservation restaurantReservation = RestaurantReservationJson::fromJSON(restaurantReservationJSON);

        // TODO: save the hotel reservation
        JSONRestaurantReservationRepository{}.update(restaurantReservation);

        std::cout << "updated restaurantreservation: " << restaurantReservation.id << std::endl;
    };
}
