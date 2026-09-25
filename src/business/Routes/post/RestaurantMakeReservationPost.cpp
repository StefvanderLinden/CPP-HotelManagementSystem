#include "business/routes/post/RestaurantMakeReservationPost.h"
#include "model/RestaurantReservationJson.h"
#include "data/JSONRestaurantReservationRepository.h"
#include "business/authorization/AuthorizationCheck.h"
#include "json.hpp"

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

        // parse body into json object
        nlohmann::json responseJSON = nlohmann::json::parse(req.body);

        // get the password from the response json
        std::string password = responseJSON.at("password").get<std::string>();
        
        // make an authorization object to check if the password matches an account
        auto authCheck = AuthorizationCheck{password, AuthorizationType::RESTAURANT_RESERVATION_EDIT};

        // return an unauthorized message if the password doesn't match
        if (!authCheck.isAuthorized())
        {
            res.set_content("Unauthorized", "text/plain");
            return;
        }
        
        // get the reservation json from the response json
        std::string restaurantReservationJSON = responseJSON.at("reservation").dump();

        // turn JSON into RestaurantReservation Struct
        RestaurantReservation restaurantReservation = RestaurantReservationJson::fromJSON(restaurantReservationJSON);

        // Save the reservation
        JSONRestaurantReservationRepository{}.save(restaurantReservation);

        authCheck.logAuthorization("made restaurant reservation: " + std::to_string(restaurantReservation.id));
    };
}