#include "business/routes/get/management/ManagementPage.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/FileUtil.h"

RouteType ManagementPage::getRouteType()
{
    return RouteType::GET;
}

std::string ManagementPage::getPath()
{
    return "/management";
}

std::function<void(const httplib::Request &, httplib::Response &)> ManagementPage::getHandler()
{
    return [&](const auto &req, auto &res)
    {
        // Http request handling

        // Get html from file
        std::string html = PageBuilder()
            .withTemplate("../html/management/management.html")
            .fillPlaceHolders({
                {"password_modal", MolvenoUtil::getStringFromFile("../html/passwordmodal.html")},
                {"navbar", MolvenoUtil::getStringFromFile("../html/navigationBar.html")}
            })
            .build();

        res.set_content(html, "text/html");
    };
}