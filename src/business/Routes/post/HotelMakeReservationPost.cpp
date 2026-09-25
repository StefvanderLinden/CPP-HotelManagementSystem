#include "business/routes/post/HotelMakeReservationPost.h"
#include "model/HotelReservationJson.h"
#include "data/JSONHotelReservationRepository.h"
#include "business/authorization/AuthorizationCheck.h"
#include "json.hpp"
RouteType HotelMakeReservationPost::getRouteType()
{
    return RouteType::POST;
}

std::string HotelMakeReservationPost::getPath()
{
    return "/post/hotel/make_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelMakeReservationPost::getHandler()
{
    return [](const httplib::Request& req, httplib::Response& res) {
        // Http request handling

        // parse body into json object
        nlohmann::json responseJSON = nlohmann::json::parse(req.body);

        // get the password from the response json
        std::string password = responseJSON.at("password").get<std::string>();

        // make an authorization object to check if the password matches an account
        auto authCheck = AuthorizationCheck{password, AuthorizationType::HOTEL_RESERVATION_EDIT};

        // return an unauthorized message if the password doesn't match
        if (!authCheck.isAuthorized())
        {
            res.set_content("Unauthorized", "text/plain");
            return;
        }

        // get the reservation json from the response json
        std::string hotelReservationJSON = responseJSON.at("reservation").dump();

        // turn JSON into HotelReservation Struct
        HotelReservation hotelReservation = HotelReservationJson::JSONToHotelReservation(hotelReservationJSON);

        // TODO: save the hotel reservation
        JSONHotelReservationRepository{}.save(hotelReservation);

        authCheck.logAuthorization("made hotel reservation: " + std::to_string(hotelReservation.bookingNumber));
        res.set_content("saved hotelreservation", "text/plain");
    };
}