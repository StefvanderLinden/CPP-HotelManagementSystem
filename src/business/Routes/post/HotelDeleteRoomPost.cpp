#include "business/routes/post/HotelDeleteRoomPost.h"
#include "data/JSONHotelRoomRepository.h"

RouteType HotelDeleteRoomPost::getRouteType() { return RouteType::POST; }

std::string HotelDeleteRoomPost::getPath() { return "/post/hotel/delete_room"; }

std::function<void(const httplib::Request &, httplib::Response &)> HotelDeleteRoomPost::getHandler() {
    return [](const httplib::Request &req, httplib::Response &res) {
        int roomNumber = std::stoi(req.body);
        JSONHotelRoomRepository{}.remove(roomNumber);
    };
}