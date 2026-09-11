#include "business/Routes/post/HotelDeleteReservationPost.h"
#include "model/HotelReservationJson.h"
#include "data/JSONHotelReservationRepository.h"

RouteType HotelDeleteReservationPost::getRouteType() {
    return RouteType::POST;
}

std::string HotelDeleteReservationPost::getPath() {
    return "/post/hotel/delete_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelDeleteReservationPost::getHandler() {
    return [](const httplib::Request &req, httplib::Response &res) {
        long bookingNumber = std::stoi(req.body);

        JSONHotelReservationRepository{}.remove(bookingNumber);
        std::cout << "Deleted restaurantreservation: " << bookingNumber << std::endl;
    };
}