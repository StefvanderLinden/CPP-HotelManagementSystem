#include "business/Routes/get/EditGuestPage.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/FileUtil.h"
#include "util/JSONUtil.h"
#include "data/JSONGuestRepository.h"

using json = nlohmann::json;

RouteType EditGuestPage::getRouteType() {
    return RouteType::GET;
}

std::string EditGuestPage::getPath() {
    return "/guests/edit_guest";
}

std::function<void(const httplib::Request &, httplib::Response &)> EditGuestPage::getHandler() {
    return [](const auto &req, auto &res) {
        std::string html = PageBuilder()
            .withTemplate("../html/guests/new_guest.html")
            .fillPlaceHolders({
                {"navbar", MolvenoUtil::getStringFromFile("../html/navigationBar.html")},
                {"password_modal", MolvenoUtil::getStringFromFile("../html/passwordmodal.html")}
            })
            .build();
        html += "<script>";

        std::string guestJson;

        if (req.has_param("guestID")) {
            int guestID = std::stoi(req.get_param_value("guestID"));
            auto selectedGuest = JSONGuestRepository{}.findByGuestId(guestID);
            guestJson = MolvenoUtil::guestToJSON(selectedGuest).dump();
        }

        html += "\n const guest_data = " + guestJson + ";\n";
        html += MolvenoUtil::getStringFromFile("../html/guests/edit_guest.js");
        html += "</script>";

        res.set_content(html, "text/html");
    };
}
