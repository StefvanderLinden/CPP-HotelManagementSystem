#include "business/routes/post/management/DeleteAccountPost.h"
#include "data/JSONAuthorizationRepository.h"
#include "business/authorization/AuthorizationCheck.h"
#include "util/JSONUtil.h"

RouteType DeleteAccountPost::getRouteType()
{
    return RouteType::POST;
}

std::string DeleteAccountPost::getPath()
{
    return "/post/management/delete_account";
}

std::function<void(const httplib::Request &, httplib::Response &)> DeleteAccountPost::getHandler()
{
    return [&](const httplib::Request &req, httplib::Response &res) {
        // Http request handling

        // get json from request
        auto json = nlohmann::json::parse(req.body);

        // get password json
        std::string password = json.at("password").get<std::string>();

        auto authCheck = AuthorizationCheck{password, AuthorizationType::EDIT_PASSWORD};

        if (!authCheck.isAuthorized()) {
            res.set_content("Unauthorized", "text/plain");
            return;
        }

        // get id from json
        long id = json.at("id").get<long>();

        auto name = JSONAuthorizationRepository{}.findById(id).user;

        JSONAuthorizationRepository{}.remove(id);
        
        authCheck.logAuthorization("Account verwijderd: " + name + ", id = " + std::to_string(id));

        res.set_content("Account deleted", "text/plain");
    };
}