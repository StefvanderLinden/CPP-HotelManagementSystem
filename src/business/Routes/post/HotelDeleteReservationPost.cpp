#include "business/Routes/post/HotelDeleteReservationPost.h"
#include "model/HotelReservationJson.h"
#include "data/JSONHotelReservationRepository.h"
#include "business/authorization/AuthorizationCheck.h"
#include "data/JSONGuestRepository.h"
#include "json.hpp"

RouteType HotelDeleteReservationPost::getRouteType() {
    return RouteType::POST;
}

std::string HotelDeleteReservationPost::getPath() {
    return "/post/hotel/delete_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelDeleteReservationPost::getHandler() {
    return [](const httplib::Request &req, httplib::Response &res) {
        // parse body into json object
        nlohmann::json responseJSON = nlohmann::json::parse(req.body);

        // get the password from the response json
        std::string password = responseJSON.at("password").get<std::string>();

        // make an authorization object to check if the password matches an account
        auto authCheck = AuthorizationCheck{password, AuthorizationType::HOTEL_RESERVATION_DELETE};

        // return an unauthorized message if the password doesn't match
        if (!authCheck.isAuthorized()) {
            res.status = httplib::StatusCode::Unauthorized_401;
            return;
        }

        // get the booking number from the response json
        long bookingNumber = responseJSON.at("bookingNumber").get<long>();

        auto guestID = JSONHotelReservationRepository{}.findByBookingNumber(bookingNumber).contactGuestID;

        auto guest = JSONGuestRepository{}.findByGuestId(guestID);

        auto guestName = guest.firstName + " " + guest.surname;

        JSONHotelReservationRepository{}.remove(bookingNumber);

        authCheck.logAuthorization("hotel boeking verwijderd: " + guestName + ", nr = " + std::to_string(bookingNumber));
    };
}