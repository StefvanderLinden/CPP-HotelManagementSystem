#include "presentation/htmlBuilders/PageBuilder.h"
#include "business/Routes/get/HomePage.h"
#include "util/FileUtil.h"

RouteType HomePage::getRouteType()
{
    return RouteType::GET;
}

std::string HomePage::getPath()
{
    return "/home";
}

std::function<void(const httplib::Request &, httplib::Response &)> HomePage::getHandler()
{
    return [](const auto& req, auto& res){
        // Http request handling

        // Get reservation form html from file
        std::string html = PageBuilder()
            .withTemplate("../html/homePage.html")
            .fillPlaceHolders({{"navbar", MolvenoUtil::getStringFromFile("../html/navigationBar.html")}})
            .build();
        html += "<script>";

        res.set_content(html, "text/html");
    };
}
