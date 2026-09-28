#include "business/routes/post/HotelMakeReservationPost.h"
#include "model/HotelReservationJson.h"
#include "data/JSONHotelReservationRepository.h"
#include "business/authorization/AuthorizationCheck.h"
#include "data/JSONGuestRepository.h"
#include "json.hpp"
#include "business/hotel/HotelService.h"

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
            res.status = httplib::StatusCode::Unauthorized_401;
            return;
        }

        // get the reservation json from the response json
        std::string hotelReservationJSON = responseJSON.at("reservation").dump();

        // turn JSON into HotelReservation Struct
        HotelReservation hotelReservation = HotelReservationJson::JSONToHotelReservation(hotelReservationJSON);

        // validation
        std::string invalidResOutputMessage{};
        if(!HotelService{}.isValidReservation(hotelReservation, invalidResOutputMessage)){
            res.status = httplib::StatusCode::Conflict_409;
            res.set_content(invalidResOutputMessage, "text/plain");
            return;
        }

        // TODO: save the hotel reservation
        JSONHotelReservationRepository{}.save(hotelReservation);

        auto guest = JSONGuestRepository{}.findByGuestId(hotelReservation.contactGuestID);

        auto guestName = guest.firstName + " " + guest.surname;

        authCheck.logAuthorization("hotel boeking gemaakt: " + guestName + ", nr = " + std::to_string(hotelReservation.bookingNumber));
        res.set_content("saved hotelreservation", "text/plain");
    };
}