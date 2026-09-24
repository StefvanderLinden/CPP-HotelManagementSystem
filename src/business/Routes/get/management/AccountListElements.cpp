#include "business/Routes/get/management/AccountListElements.h"
#include "data/JSONAuthorizationRepository.h"
#include "inja.hpp"
#include "util/FileUtil.h"

RouteType AccountListElements::getRouteType()
{
    return RouteType::GET;
}

std::string AccountListElements::getPath()
{
    return "/get/management/accountlist";
}

std::function<void(const httplib::Request &, httplib::Response &)> AccountListElements::getHandler()
{
    return [](const httplib::Request &req, httplib::Response &res) {
        auto accountList = JSONAuthorizationRepository{}.findAll();

        inja::Environment env;
        json data;
        data["rows"] = {};

        for (const auto &[key, account] : accountList)
        {
            nlohmann::json row;
            row["user"] = account.user;
            row["password"] = account.password;
            row["id"] = account.id;
            row["hotel_reservation_edit"] = 
                account.authorizations.contains(AuthorizationType::HOTEL_RESERVATION_EDIT) ? "checked" : "";
            row["hotel_reservation_delete"] = 
                account.authorizations.contains(AuthorizationType::HOTEL_RESERVATION_DELETE) ? "checked" : "";
            row["hotel_rooms_edit"] = 
                account.authorizations.contains(AuthorizationType::HOTEL_ROOMS_EDIT) ? "checked" : "";
            row["hotel_rooms_delete"] = 
                account.authorizations.contains(AuthorizationType::HOTEL_ROOMS_DELETE) ? "checked" : "";
            row["view_log"] = 
                account.authorizations.contains(AuthorizationType::VIEW_LOG) ? "checked" : "";
            row["restaurant_reservation_edit"] = 
                account.authorizations.contains(AuthorizationType::RESTAURANT_RESERVATION_EDIT) ? "checked" : "";
            row["restaurant_reservation_delete"] = 
                account.authorizations.contains(AuthorizationType::RESTAURANT_RESERVATION_DELETE) ? "checked" : "";
            row["guests_edit"] = 
                account.authorizations.contains(AuthorizationType::GUESTS_EDIT) ? "checked" : "";
            row["guests_delete"] = 
                account.authorizations.contains(AuthorizationType::GUESTS_DELETE) ? "checked" : "";
            row["edit_password"] = 
                account.authorizations.contains(AuthorizationType::EDIT_PASSWORD) ? "checked" : "";
            data["rows"].push_back(row);
        }
        
        auto html = MolvenoUtil::getStringFromFile("../html//management/account_element.html");

        res.set_content(env.render(html, data), "text/html");
    };
}