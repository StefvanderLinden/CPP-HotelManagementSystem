#include "business/Routes/post/HotelEditReservationPost.h"
#include "model/HotelReservationJson.h"
#include "data/JSONHotelReservationRepository.h"
#include "data/JSONGuestRepository.h"
#include "business/authorization/AuthorizationCheck.h"
#include "json.hpp"
#include "business/hotel/HotelService.h"

RouteType HotelEditReservationPost::getRouteType()
{
    return RouteType::POST;
}

std::string HotelEditReservationPost::getPath()
{
    return "/post/hotel/edit_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelEditReservationPost::getHandler()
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
        if(!HotelService{}.isValidReservation(hotelReservation, invalidResOutputMessage, hotelReservation.bookingNumber)){
            res.status = httplib::StatusCode::Conflict_409;
            res.set_content(invalidResOutputMessage, "text/plain");
            return;
        }

        // update the hotel reservation
        JSONHotelReservationRepository{}.update(hotelReservation);

        auto guestID = JSONHotelReservationRepository{}.findByBookingNumber(hotelReservation.bookingNumber).contactGuestID;

        auto guest = JSONGuestRepository{}.findByGuestId(guestID);

        auto guestName = guest.firstName + " " + guest.surname;

        authCheck.logAuthorization("Hotel boeking bijgewerkt: " + guestName + ", nr = " + std::to_string(hotelReservation.bookingNumber));
    };
}
