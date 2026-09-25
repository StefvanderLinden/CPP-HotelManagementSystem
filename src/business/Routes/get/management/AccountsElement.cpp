#include "business/routes/get/management/AccountsElement.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/FileUtil.h"
#include "business/authorization/AuthorizationCheck.h"
#include "json.hpp"

RouteType AccountsElement::getRouteType()
{
    return RouteType::POST;
}

std::string AccountsElement::getPath()
{
    return "/management/accounts";
}

std::function<void(const httplib::Request &, httplib::Response &)> AccountsElement::getHandler()
{
    return [&](const auto& req, auto& res) {
        // Http request handling

        // parse body into json object
        nlohmann::json responseJSON = nlohmann::json::parse(req.body);

        // get password from body
        std::string password = responseJSON.at("password").get<std::string>();

        std::cout << "password: " << password << std::endl;

        // make an authorization object to check if the password matches an account
        auto authCheck = AuthorizationCheck{password, AuthorizationType::EDIT_PASSWORD};

        // return an unauthorized message if the password doesn't match
        if (!authCheck.isAuthorized()) {
            res.set_content("Unauthorized", "text/plain");
            return;
        }

        // Get html from file
        std::string html = PageBuilder()
            .withTemplate("../html/management/accounts.html")
            .build();

        res.set_content(html, "text/html");
    };
}