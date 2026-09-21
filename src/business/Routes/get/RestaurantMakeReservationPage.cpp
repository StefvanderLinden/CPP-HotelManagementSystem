#include "business/routes/get/RestaurantMakeReservationPage.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "presentation/htmlBuilders/OptionsBuilder.h"
#include "util/FileUtil.h"
#include "data/JSONGuestRepository.h"

RouteType RestaurantMakeReservationPage::getRouteType()
{
    return RouteType::GET;
}

std::string RestaurantMakeReservationPage::getPath()
{
    return "/restaurant/make_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantMakeReservationPage::getHandler()
{
    return [&](const auto &req, auto &res) {
        // Http request handling

        // Get html from file
        std::string html = PageBuilder()
            .withTemplate("../html/restaurant/make_reservation.html")
            .fillPlaceHolders({
                {"navbar", MolvenoUtil::getStringFromFile("../html/navigationBar.html")},
                {"password_modal", MolvenoUtil::getStringFromFile("../html/passwordmodal.html")},
                {"guestOptions", OptionsBuilder()
                    .withOptions(getGuestsOptions())
                    .build()
                }
            })
            .build();

        res.set_content(html, "text/html");
    };
}

std::vector<std::string> RestaurantMakeReservationPage::getGuestsOptions()
{
    std::unordered_map<long, Guest> guests = JSONGuestRepository{}.findAll();
    std::vector<std::string> guestOptions{};
    std::transform(
        guests.begin(), guests.end(),
        std::back_inserter(guestOptions),
        [](const auto &guest)
        {
            return guest.second.firstName + " " + guest.second.surname;
        });
    return guestOptions;
}
