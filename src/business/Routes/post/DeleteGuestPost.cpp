#include "business/Routes/post/DeleteGuestPost.h"
#include "model/Guest.h"
#include "data/JSONGuestRepository.h"
#include "business/authorization/AuthorizationCheck.h"
#include "json.hpp"

RouteType DeleteGuestPost::getRouteType() {
    return RouteType::POST;
}

std::string DeleteGuestPost::getPath() {
    return "/post/guests/delete_guest";
}

std::function<void(const httplib::Request &, httplib::Response &)> DeleteGuestPost::getHandler() {
    return [](const httplib::Request &req, httplib::Response &res) {
        nlohmann::json responseJSON = nlohmann::json::parse(req.body);

        std::string password = responseJSON.at("password").get<std::string>();
        auto authCheck = AuthorizationCheck{password, AuthorizationType::GUESTS_DELETE};

        if (!authCheck.isAuthorized()) {
            res.status = httplib::StatusCode::Unauthorized_401;
            return;
        }

        long guestID = responseJSON.at("guestID").get<long>();

        auto guestName = JSONGuestRepository{}.findByGuestId(guestID).firstName + " " + JSONGuestRepository{}.findByGuestId(guestID).surname;

        JSONGuestRepository{}.remove(guestID);
        authCheck.logAuthorization("gast verwijderd : " + guestName + ", id = " + std::to_string(guestID));
    };
}