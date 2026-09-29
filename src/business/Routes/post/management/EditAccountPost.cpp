#include "business/routes/post/management/EditAccountPost.h"
#include "data/JSONAuthorizationRepository.h"
#include "business/authorization/AuthorizationCheck.h"
#include "util/JSONUtil.h"
#include "json.hpp"
#include "business/authorization/AuthorizationService.h"

RouteType EditAccountPost::getRouteType()
{
    return RouteType::POST;
}

std::string EditAccountPost::getPath()
{
    return "/post/management/edit_account";
}

std::function<void(const httplib::Request &, httplib::Response &)> EditAccountPost::getHandler()
{
    return [&](const httplib::Request &req, httplib::Response &res) {
        // Http request handling

        // get json from request
        auto json = nlohmann::json::parse(req.body);

        // get password json
        std::string password = json.at("password").get<std::string>();

        auto authCheck = AuthorizationCheck{password, AuthorizationType::EDIT_PASSWORD};

        if (!authCheck.isAuthorized()) {
            res.status = httplib::StatusCode::Unauthorized_401;
            return;
        }

        // get the account json from the response json
        nlohmann::json accountJSON = json.at("account");

        // turn json into account object
        auto account = MolvenoUtil::jsonToExistingAuthorizationAccount(json.at("account"));

        // validation
        std::string invalidResOutputMessage{};
        if(!AuthorizationService{}.isValidAccount(account, invalidResOutputMessage)){
            res.status = httplib::StatusCode::Conflict_409;
            res.set_content(invalidResOutputMessage, "text/plain");
            return;
        }

        // update account
        JSONAuthorizationRepository{}.update(account);

        authCheck.logAuthorization("account bijgewerkt: " + account.user + ", id = " + std::to_string(account.id));

        res.set_content("Account updated", "text/plain");
    };
}