#include "business/routes/get/NewGuestPage.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "presentation/htmlBuilders/OptionsBuilder.h"
#include "util/FileUtil.h"

RouteType NewGuestPage::getRouteType() {
    return RouteType::GET;
}

std::string NewGuestPage::getPath() {
    return "/guests/new_guest";
}

std::function<void(const httplib::Request &, httplib::Response &)> NewGuestPage::getHandler() {
    return [&](const auto &req, auto &res) {
        // Http request handling

        // Get html from file
        std::string html = PageBuilder()
            .withTemplate("../html/guests/new_guest.html")
            .fillPlaceHolders({
                {"password_modal", MolvenoUtil::getStringFromFile("../html/passwordmodal.html")},
                {"navbar", MolvenoUtil::getStringFromFile("../html/navigationBar.html")},
            })
            .build();

        res.set_content(html, "text/html");
    };
}