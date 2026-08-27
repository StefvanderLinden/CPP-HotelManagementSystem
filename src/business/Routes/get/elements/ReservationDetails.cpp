#include "business/Routes/get/elements/ReservationDetails.h"
#include <unordered_map>
#include "presentation/htmlBuilders/PageBuilder.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "util/EnumToString.h"
#include "util/FileUtil.h"


RouteType ReservationDetails::getRouteType() { return RouteType::GET; }

std::string ReservationDetails::getPath() { return "/hotel/elements/details"; }

std::function<void(const httplib::Request &, httplib::Response &)>
ReservationDetails::getHandler() {
  return [&](const httplib::Request &req, httplib::Response &res) {
    
  };
}

std::string ReservationDetails::getDetails(HotelReservation selected) {
  PageBuilder pageBuilder;
  std::string html =
  MolvenoUtil::getStringFromFile(
            "../html/hotel/reservationdetails.html");
  std::unordered_map<std::string, std::string> replacements;
  Guest guest = guestRepository->findByGuestId(selected.contactGuestID);
        replacements["mailAddress"] = guest.mailAddress;
        replacements["phoneNum"] = guest.phoneNum;
        replacements["numberOfGuests"] =
            std::to_string(selected.numberOfGuests);
        replacements["paid"] = selected.isPaid ? "Ja" : "Nee";
        replacements["hasBreakfast"] = selected.hasBreakfast ? "Ja" : "Nee";
        replacements["paymentMethod"] =
            EnumToString::getPaymentMethodString(selected.paymentMethod);
        replacements["bookingNumber"] = std::to_string(selected.bookingNumber);
        replacements["startDate"] = 
            std::format("{:%Y-%m-%d}", selected.startDate);
        replacements["endDate"] = std::format("{:%Y-%m-%d}", selected.endDate);
        replacements["firstName"] = guest.firstName;
        replacements["surname"] = guest.surname;
        replacements["comments"] =
            selected.comments.empty() ? "Geen opmerkingen" : selected.comments;
        auto allHotelRooms = hotelRoomRepository->findAll();
        std::vector<HotelRoom> rooms;
        for (const auto &room : selected.roomList) {
          rooms.push_back(allHotelRooms[room]);
        }
        replacements["rooms"] =
            rooms.empty() ? "Geen kamers" : getRoomsTable(rooms);
        return pageBuilder.withTemplate(html).fillPlaceHolders(replacements).build();
}

std::string
ReservationDetails::getRoomsTable(const std::vector<HotelRoom> &rooms) {
  TableBuilder tableBuilder;
  std::vector<std::string> headers = {"nr", "type", "aantal gasten"};
  std::vector<std::vector<std::string>> data;
  for (const auto &room : rooms) {

    data.push_back({std::to_string(room.roomNum),
                    EnumToString::getRoomTypeString(room.roomType),
                    std::to_string(room.guestNum)});
  }
  return "<table class=\"table\">" +
         tableBuilder.withHeaders(headers).withData(data).build() + "</table>";
}
    
