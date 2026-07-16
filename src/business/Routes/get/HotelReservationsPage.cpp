#include "business/routes/get/HotelReservationsPage.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/GuestEnumToString.h"

RouteType HotelReservationsPage::getRouteType()
{
    return RouteType::GET;
}

std::string HotelReservationsPage::getPath()
{
    return "/hotel/reservations";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelReservationsPage::getHandler()
{
    return [&](const httplib::Request& req, httplib::Response& res) {
        PageBuilder pageBuilder;
        pageBuilder.withTemplate("../html/hotel/reservations.html");
        std::unordered_map<std::string, std::string> replacements;
        if (true)
        {
            auto guest = selected.contact;
            replacements["mailAddress"] = guest.mailAddress;
            replacements["phoneNum"] = guest.phoneNum;
            replacements["numberOfGuests"] = std::to_string(selected.numberOfGuests);
            replacements["paid"] = selected.isPaid ? "Ja" : "Nee";
            replacements["hasBreakfast"] = selected.hasBreakfast ? "Ja" : "Nee";
            replacements["paymentMethod"] = GuestEnums::getPaymentMethodString(selected.paymentMethod);
            replacements["bookingNumber"] = std::to_string(selected.bookingNumber);
            replacements["startDate"] = std::format("{:%Y-%m-%d}", selected.startDate);
            replacements["endDate"] = std::format("{:%Y-%m-%d}", selected.endDate);
            replacements["firstName"] = guest.firstName;
            replacements["surname"] = guest.surname;
            replacements["comments"] = selected.comments.empty() ? "Geen opmerkingen" : selected.comments;
            replacements["rooms"] = [&]() {
                std::string roomNumbers;
                for (const auto& room : selected.roomList) {
                    if (!roomNumbers.empty()) {
                        roomNumbers += ", ";
                    }
                    roomNumbers += std::to_string(room.roomNum);
                }
                return roomNumbers.empty() ? "Geen kamers" : roomNumbers;
            }();
        }
        pageBuilder.fillPlaceHolders(replacements);
        // Http request handling
        res.set_content(pageBuilder.build(), "text/html");
    };
}
