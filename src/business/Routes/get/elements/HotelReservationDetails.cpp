#include "business/Routes/get/elements/HotelReservationDetails.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "util/EnumToString.h"
#include <unordered_map>

RouteType HotelReservationDetails::getRouteType() { return RouteType::GET; }

std::string HotelReservationDetails::getPath() {
  return "/hotel/reservations/elements/details";
}

std::function<void(const httplib::Request &, httplib::Response &)>
HotelReservationDetails::getHandler() {

  return [&](const httplib::Request &req, httplib::Response &res) {
    int bookingNumber = std::stoi(req.get_param_value("bookingNumber"));

    res.set_content(getDetails(bookingNumber), "text/html");
  };
}

std::string HotelReservationDetails::getDetails(int bookingNumber) {
  HotelReservation selected =
      hotelReservationRepository->findByBookingNumber(bookingNumber);
  PageBuilder pageBuilder;
  std::unordered_map<std::string, std::string> replacements;
  Guest guest = guestRepository->findByGuestId(selected.contactGuestID);
  replacements["mailAddress"] = guest.mailAddress;
  replacements["phoneNum"] = guest.phoneNum;
  replacements["numberOfGuests"] = std::to_string(selected.numberOfGuests);
  replacements["paid"] = selected.isPaid ? "Ja" : "Nee";
  replacements["hasBreakfast"] = selected.hasBreakfast ? "Ja" : "Nee";
  replacements["paymentMethod"] =
      EnumToString::getPaymentMethodString(selected.paymentMethod);
  replacements["bookingNumber"] = std::to_string(selected.bookingNumber);
  replacements["startDate"] = std::format("{:%Y-%m-%d}", selected.startDate);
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
  replacements["rooms"] = rooms.empty() ? "Geen kamers" : getRoomsTable(rooms);
  return pageBuilder.withTemplate("../html/hotel/reservationdetails.html")
      .fillPlaceHolders(replacements)
      .build();
}

std::string
HotelReservationDetails::getRoomsTable(const std::vector<HotelRoom> &rooms) {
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
