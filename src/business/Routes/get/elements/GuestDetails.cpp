#include "business/Routes/get/elements/GuestDetails.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "business/guests/GuestService.h"
#include "util/EnumToString.h"
#include <unordered_map>

RouteType GuestDetails::getRouteType() { return RouteType::GET; }

std::string GuestDetails::getPath() {
    return "/guests/overview/elements/details";
}

std::function<void(const httplib::Request &, httplib::Response &)>
GuestDetails::getHandler() {
    return [&](const httplib::Request &req, httplib::Response &res) {
        int guestID = std::stoi(req.get_param_value("guestID"));
        res.set_content(getDetails(guestID), "text/html");
    };
}

std::string GuestDetails::getDetails(int guestID) {
    Guest selected = guestRepository->findByGuestId(guestID);
    PageBuilder pageBuilder;
    std::unordered_map<std::string, std::string> replacements;
    replacements["guestID"] = std::to_string(guestID);
    replacements["idType"] = EnumToString::getIDTypeString(selected.idType);
    replacements["firstName"] = selected.firstName;
    replacements["surname"] = selected.surname;
    replacements["mailAddress"] = selected.mailAddress;
    replacements["homeAddress"] = selected.homeAddress;
    replacements["phoneNum"] = selected.phoneNum;

    std::string comingReservations = GuestService{}.getComingReservations(selected.id);
    replacements["reservations"] = comingReservations.empty() ? "geen" : comingReservations;


    return pageBuilder.withTemplate("../html/Guests/Details.html")
        .fillPlaceHolders(replacements)
        .build();
}