#include "business/routes/get/management/LogElement.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/FileUtil.h"

RouteType LogElement::getRouteType()
{
    return RouteType::GET;
}

std::string LogElement::getPath()
{
    return "/management/log";
}

std::function<void(const httplib::Request &, httplib::Response &)> LogElement::getHandler()
{
    return [&](const auto& req, auto& res) {
        // Http request handling

        // Get html from file
        std::string html = PageBuilder()
            .withTemplate("../html/management/log.html")
            .build();

        res.set_content(html, "text/html");
    };
}