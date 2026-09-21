#include "business/routes/post/HotelMakeReservationPost.h"
#include "model/HotelReservationJson.h"
#include "data/JSONHotelReservationRepository.h"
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

        // JSON body
        std::string hotelReservationJSON = req.body;

        // turn JSON into HotelReservation Struct
        HotelReservation hotelReservation = HotelReservationJson::JSONToHotelReservation(hotelReservationJSON);

        // TODO: save the hotel reservation
        JSONHotelReservationRepository{}.save(hotelReservation);

        std::cout << "saved hotelreservation: " << hotelReservation.bookingNumber << std::endl;
        res.set_content("saved hotelreservation", "text/plain");
    };
}