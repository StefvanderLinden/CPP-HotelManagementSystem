#include "business/Routes/get/RestaurantDashboardPage.h"
#include "util/FileUtil.h"
#include "presentation/htmlBuilders/PageBuilder.h"

RouteType RestaurantDashboardPage::getRouteType()
{
    return RouteType::GET;
}

std::string RestaurantDashboardPage::getPath()
{
    return "/restaurant/dashboard";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantDashboardPage::getHandler()
{
    return [](const auto& req, auto& res){
        // Http request handling

        // Get html from file
        std::string html = PageBuilder()
                               .withTemplate("../html/restaurant/dashboard.html")
                               .fillPlaceHolders({{"navbar", MolvenoUtil::getStringFromFile("../html/navigationBar.html")},})
                               .build();

        res.set_content(html, "text/html");
    };
}
