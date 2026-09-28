#include "business/Routes/post/RestaurantDeleteReservationPost.h"
#include "data/JSONRestaurantReservationRepository.h"
#include "business/authorization/AuthorizationCheck.h"
#include "json.hpp"

RouteType RestaurantDeleteReservationPost::getRouteType() {
    return RouteType::POST;
}

std::string RestaurantDeleteReservationPost::getPath() {
    return "/post/restaurant/delete_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantDeleteReservationPost::getHandler() {
    return [](const httplib::Request &req, httplib::Response &res) {
        // parse body into json object
        nlohmann::json responseJSON = nlohmann::json::parse(req.body);

        // get the password from the response json
        std::string password = responseJSON.at("password").get<std::string>();

        // make an authorization object to check if the password matches an account
        auto authCheck = AuthorizationCheck{password, AuthorizationType::RESTAURANT_RESERVATION_DELETE};

        // return an unauthorized message if the password doesn't match
        if (!authCheck.isAuthorized()) {
            res.status = httplib::StatusCode::Unauthorized_401;
            return;
        }

        // get the booking number from the response json
        long bookingNumber = responseJSON.at("bookingNumber").get<long>();

        auto guestName = JSONRestaurantReservationRepository{}.findById(bookingNumber).name;

        JSONRestaurantReservationRepository{}.remove(bookingNumber);

        authCheck.logAuthorization("Restaurant reservatie verwijderd: " + guestName + ", nr = " + std::to_string(bookingNumber));
    };
}