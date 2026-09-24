#include "business/routes/get/HotelMakeReservationPage.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "presentation/htmlBuilders/OptionsBuilder.h"
#include "util/FileUtil.h"
#include "data/JSONGuestRepository.h"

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
    return [&](const auto& req, auto& res) {
        // Http request handling

        // Get html from file
        std::string html = PageBuilder()
            .withTemplate("../html/hotel/make_reservation.html")
            .fillPlaceHolders({
                {"password_modal", MolvenoUtil::getStringFromFile("../html/passwordmodal.html")},
                {"navbar", MolvenoUtil::getStringFromFile("../html/navigationBar.html")},
                {"guestOptions", OptionsBuilder()
                    .withOptions(getGuestsOptions())
                    .build()
                }
            })
            .build();

        res.set_content(html, "text/html");
    };
}

std::vector<std::string> HotelMakeReservationPage::getGuestsOptions()
{
    std::unordered_map<long, Guest> guests = JSONGuestRepository{}.findAll();
    std::vector<std::string> guestOptions{};
    std::transform(
        guests.begin(), guests.end(),
        std::back_inserter(guestOptions),
        [](const auto& guest){
            return guest.second.firstName + " " + guest.second.surname + " (" + guest.second.mailAddress + ")";
        }
    );
    return guestOptions;
}
