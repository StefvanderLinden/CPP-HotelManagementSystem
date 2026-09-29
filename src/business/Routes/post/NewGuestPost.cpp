#include "business/routes/post/NewGuestPost.h"
#include "model/GuestJson.h"
#include "data/JSONGuestRepository.h"
#include "business/authorization/AuthorizationCheck.h"
#include "json.hpp"

RouteType NewGuestPost::getRouteType() {
    return RouteType::POST;
}

std::string NewGuestPost::getPath() {
    return "/post/guests/new_guest";
}

std::function<void(const httplib::Request &, httplib::Response &)> NewGuestPost::getHandler() {
    return [](const httplib::Request &req, httplib::Response &res) {
        nlohmann::json responseJSON = nlohmann::json::parse(req.body);

        std::string password = responseJSON.at("password").get<std::string>();
        auto authCheck = AuthorizationCheck{password, AuthorizationType::GUESTS_EDIT};

        if (!authCheck.isAuthorized()) {
            res.status = httplib::StatusCode::Unauthorized_401;
            return;
        }

        std::string guestJSON = responseJSON.at("guest").dump();
        Guest newGuest = GuestJson::JSONToGuest(guestJSON);

        JSONGuestRepository{}.save(newGuest);
        authCheck.logAuthorization("gast aangemaakt: " + newGuest.firstName + " " + newGuest.surname + ", id = " + std::to_string(newGuest.id));
        res.set_content("saved guest", "text/plain");
    };
}