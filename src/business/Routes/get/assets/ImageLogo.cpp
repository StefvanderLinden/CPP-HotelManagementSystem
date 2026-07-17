#include "business/routes/get/assets/ImageLogo.h"

RouteType ImageLogo::getRouteType()
{
    return RouteType::GET;
}

std::string ImageLogo::getPath()
{
    return "/assets/logo";
}

std::function<void(const httplib::Request &, httplib::Response &)> ImageLogo::getHandler()
{
    return [](const auto& req, auto& res) {
        // Http request handling

        // Get html from file
        res.set_file_content("../assets/PlaceholderLogo.png", "image/png");
        //std::string html = MolvenoUtil::getStringFromFile("../html/hotel/make_reservation.html");

        //res.set_content(html, "text/html");
    };
}