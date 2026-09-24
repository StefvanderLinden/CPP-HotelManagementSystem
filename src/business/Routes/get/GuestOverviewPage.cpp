#include "business/routes/get/GuestOverviewPage.h"
#include "model/Guest.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "util/EnumToString.h"
#include "util/FileUtil.h"
#include <string>
#include <unordered_map>

RouteType GuestOverviewPage::getRouteType() { return RouteType::GET; }

std::string GuestOverviewPage::getPath() { return "/guests/overview"; }

std::function<void(const httplib::Request &, httplib::Response &)>
GuestOverviewPage::getHandler() {
    return [&](const httplib::Request &req, httplib::Response &res) {
        PageBuilder pageBuilder;
        pageBuilder.withTemplate("../html/guests/overview.html");

        std::unordered_map<std::string, std::string> htmlInserts;
        std::unordered_map<std::string, std::string> replacements;
        auto guests = guestRepository->findAll();

        selected = Guest{};
        // std::string newGuestLink = "/guests/new_guest";
        // replacements["newGuestLink"] = newGuestLink;
        htmlInserts["guestDetails"] = R"(
        <div class="border rounded-3 p-3 h-100
                    d-flex align-items-center
                    justify-content-center">

            <h5 class="text-muted text-center">
                Selecteer een gast
            </h5>

        </div>)";
    
        std::string tableHtml = table.getTable(guests, -1, "/guests/overview?guestID=", -1, false);
        htmlInserts["table"] = tableHtml;
        htmlInserts["navbar"] = MolvenoUtil::getStringFromFile("../html/navigationBar.html");
        pageBuilder.fillPlaceHolders(htmlInserts).fillPlaceHolders(replacements);
        res.set_content(pageBuilder.build(), "text/html");
    };
}