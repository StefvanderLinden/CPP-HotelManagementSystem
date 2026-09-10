#include "business/routes/get/RestaurantReservationsPage.h"

RouteType RestaurantReservationsPage::getRouteType()
{
    return RouteType::GET;
}

std::string RestaurantReservationsPage::getPath()
{
    return "/restaurant/reservations";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantReservationsPage::getHandler()
{
    return [&](const auto &req, auto &res)
    {
        std::string html = "restaurant reservations page";

        res.set_content(html, "text/html");
    };
}
