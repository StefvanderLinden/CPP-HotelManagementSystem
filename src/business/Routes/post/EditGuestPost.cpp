#include "business/Routes/post/EditGuestPost.h"
#include "model/GuestJson.h"
#include "data/JSONGuestRepository.h"
#include "business/authorization/AuthorizationCheck.h"
#include "json.hpp"

RouteType EditGuestPost::getRouteType() {
    return RouteType::POST;
}

std::string EditGuestPost::getPath() {
    return "/post/guests/edit_guest";
}

std::function<void(const httplib::Request &, httplib::Response &)> EditGuestPost::getHandler() {
    return [](const httplib::Request &req, httplib::Response &res) {
        nlohmann::json responseJSON = nlohmann::json::parse(req.body);
        std::string password = responseJSON.at("password").get<std::string>();

        auto authCheck = AuthorizationCheck{password, AuthorizationType::EDIT_GUESTS};

        if (!authCheck.isAuthorized()) {
            res.set_content("Unauthorized", "text/plain");
            return;
        }

        std::string guestJSON = responseJSON.at("guest").dump();
        Guest guest = GuestJson::JSONToGuest(guestJSON);

        JSONGuestRepository{}.update(guest);
        std::cout << "updated guest: " << guest.id << std::endl;
    };
}
