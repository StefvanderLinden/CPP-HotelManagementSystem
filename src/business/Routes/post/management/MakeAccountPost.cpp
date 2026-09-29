#include "business/routes/post/management/MakeAccountPost.h"
#include "business/authorization/AuthorizationCheck.h"
#include "json.hpp"
#include "util/JSONUtil.h"
#include "data/JSONAuthorizationRepository.h"
#include "business/authorization/AuthorizationService.h"

RouteType MakeAccountPost::getRouteType()
{
    return RouteType::POST;
}

std::string MakeAccountPost::getPath()
{
    return std::string("/post/management/make_account");
}

std::function<void(const httplib::Request &, httplib::Response &)> MakeAccountPost::getHandler()
{
    return [](const httplib::Request& req, httplib::Response& res) {
        // Http request handling

        // parse body into json object
        nlohmann::json responseJSON = nlohmann::json::parse(req.body);

        // get the password from the response json
        std::string password = responseJSON.at("password").get<std::string>();

        // make an authorization object to check if the password matches an account
        auto authCheck = AuthorizationCheck{password, AuthorizationType::EDIT_PASSWORD};

        // return an unauthorized message if the password doesn't match
        if (!authCheck.isAuthorized())
        {
            res.status = httplib::StatusCode::Unauthorized_401;
            return;
        }

        // get the account json from the response json
        json accountJSON = responseJSON.at("account");

        // turn JSON into Account Struct
        auto account = MolvenoUtil::jsonToNewAuthorizationAccount(accountJSON);

        // validation
        std::string invalidResOutputMessage{};
        if(!AuthorizationService{}.isValidAccount(account, invalidResOutputMessage)){
            res.status = httplib::StatusCode::Conflict_409;
            res.set_content(invalidResOutputMessage, "text/plain");
            return;
        }

        // save the account
        JSONAuthorizationRepository{}.save(account);

        authCheck.logAuthorization("account gemaakt: " + account.user + ", id = " + std::to_string(account.id));

        res.set_content("saved account", "text/plain");
    };
}
