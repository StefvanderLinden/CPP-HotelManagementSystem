#include "business/routes/get/management/AccountsElement.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/FileUtil.h"

RouteType AccountsElement::getRouteType()
{
    return RouteType::GET;
}

std::string AccountsElement::getPath()
{
    return "/management/accounts";
}

std::function<void(const httplib::Request &, httplib::Response &)> AccountsElement::getHandler()
{
    return [&](const auto& req, auto& res) {
        // Http request handling

        // Get html from file
        std::string html = PageBuilder()
            .withTemplate("../html/management/accounts.html")
            .build();

        res.set_content(html, "text/html");
    };
}