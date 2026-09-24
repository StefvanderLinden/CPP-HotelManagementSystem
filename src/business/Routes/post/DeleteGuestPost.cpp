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
        // parse body into json object
        nlohmann::json responseJSON = nlohmann::json::parse(req.body);

        std::cout << responseJSON << std::endl;

        // get the password from the response json
        std::string password = responseJSON.at("password").get<std::string>();

        // make an authorization object to check if the password matches an account
        auto authCheck = AuthorizationCheck{password, AuthorizationType::EDIT_GUESTS};

        // return an unauthorized message if the password doesn't match
        if (!authCheck.isAuthorized()) {
            res.set_content("Unauthorized", "text/plain");
            return;
        }

        // get the booking number from the response json
        long guestID = responseJSON.at("guestID").get<long>();

        JSONGuestRepository{}.remove(guestID);
    };
}