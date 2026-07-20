#include "business/routes/get/HotelMakeReservationPage.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/FileUtil.h"

RouteType HotelMakeReservationPage::getRouteType()
{
    return RouteType::GET;
}

std::string HotelMakeReservationPage::getPath()
{
    return "/hotel/make_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelMakeReservationPage::getHandler()
{
    return [](const auto& req, auto& res) {
        // Http request handling

        // Get html from file
        std::string html = PageBuilder()
            .withTemplate("../html/hotel/make_reservation.html")
            .fillPlaceHolders({{"navbar", MolvenoUtil::getStringFromFile("../html/navigationBar.html")}})
            .build();

        res.set_content(html, "text/html");
    };
}
