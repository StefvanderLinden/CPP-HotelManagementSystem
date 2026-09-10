#include "business/Routes/post/HotelEditReservationPost.h"
#include "model/HotelReservationJson.h"
#include "data/JSONHotelReservationRepository.h"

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

        // JSON body
        std::string hotelReservationJSON = req.body;

        // turn JSON into HotelReservation Struct
        HotelReservation hotelReservation = HotelReservationJson::JSONToHotelReservation(hotelReservationJSON);

        // TODO: save the hotel reservation
        JSONHotelReservationRepository{}.update(hotelReservation);

        std::cout << "updated hotelreservation: " << hotelReservation.bookingNumber << std::endl;
    };
}
