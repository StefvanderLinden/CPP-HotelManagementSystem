#include "business/Routes/post/RestaurantEditReservationPost.h"
#include "model/RestaurantReservationJson.h"
#include "data/JSONRestaurantReservationRepository.h"
#include "business/authorization/AuthorizationCheck.h"
#include "json.hpp"
#include "business/restaurant/RestaurantService.h"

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
        
        // parse body into json object
        nlohmann::json responseJSON = nlohmann::json::parse(req.body);

        // get the password from the response json
        std::string password = responseJSON.at("password").get<std::string>();

        // make an authorization object to check if the password matches an account
        auto authCheck = AuthorizationCheck{password, AuthorizationType::RESTAURANT_RESERVATION_EDIT};

        // return an unauthorized message if the password doesn't match
        if (!authCheck.isAuthorized())
        {
            res.status = httplib::StatusCode::Unauthorized_401;
            return;
        }

        // get the reservation json from the response json
        std::string restaurantReservationJSON = responseJSON.at("reservation").dump();

        // turn JSON into RestaurantReservation Struct
        RestaurantReservation restaurantReservation = RestaurantReservationJson::fromJSON(restaurantReservationJSON);

        // validation
        std::string invalidResOutputMessage{};
        if(!RestaurantService{}.isValidReservation(restaurantReservation, invalidResOutputMessage, restaurantReservation.id)){
            res.status = httplib::StatusCode::Conflict_409;
            res.set_content(invalidResOutputMessage, "text/plain");
            return;
        }

        // update the restaurant reservation
        JSONRestaurantReservationRepository{}.update(restaurantReservation);

        authCheck.logAuthorization("Restaurant reservatie bijgewerkt: " + restaurantReservation.name + ", nr = " + std::to_string(restaurantReservation.id));
    };
}
