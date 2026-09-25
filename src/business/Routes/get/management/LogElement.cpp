#include "business/routes/get/management/LogElement.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/FileUtil.h"
#include "business/authorization/AuthorizationCheck.h"
#include "util/JSONUtil.h"
#include "inja.hpp"
#include "json.hpp"

RouteType LogElement::getRouteType()
{
    return RouteType::POST;
}

std::string LogElement::getPath()
{
    return "/management/log";
}

std::function<void(const httplib::Request &, httplib::Response &)> LogElement::getHandler()
{
    return [&](const auto& req, auto& res) {
        // Http request handling

        // parse body into json object
        nlohmann::json jsonBody = nlohmann::json::parse(req.body);

        // get password from body 
        std::string password = jsonBody.at("password").get<std::string>();

        // make an authorization object to check if the password matches an account
        auto authCheck = AuthorizationCheck{password, AuthorizationType::VIEW_LOG};

        // return an unauthorized message if the password doesn't match
        if (!authCheck.isAuthorized()) {
            res.set_content("Unauthorized", "text/plain");
            return;
        }

        inja::Environment env;
        nlohmann::json data;

        data["logData"] = MolvenoUtil::readJSONData("../assets/log.json");

        // Get html from file
        std::string html = MolvenoUtil::getStringFromFile("../html/management/log.html");

        res.set_content(env.render(html, data), "text/html");
    };
}