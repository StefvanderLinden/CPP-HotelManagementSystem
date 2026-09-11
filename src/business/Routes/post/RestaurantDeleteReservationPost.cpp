#include "business/Routes/post/RestaurantDeleteReservationPost.h"
#include "data/JSONRestaurantReservationRepository.h"

RouteType RestaurantDeleteReservationPost::getRouteType() {
    return RouteType::POST;
}

std::string RestaurantDeleteReservationPost::getPath() {
    return "/post/restaurant/delete_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantDeleteReservationPost::getHandler() {
    return [](const httplib::Request &req, httplib::Response &res) {
        long bookingNumber = std::stoi(req.body);

        JSONRestaurantReservationRepository{}.remove(bookingNumber);
        std::cout << "Deleted restaurantreservation: " << bookingNumber << std::endl;
    };
}