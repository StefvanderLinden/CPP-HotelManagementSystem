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
        res.set_file_content("../assets/PlaceholderLogo.png", "image/png");
    };
}