#include "business/routes/get/HotelReservationsPage.h"
#include "data/JSONGuestRepository.h"
#include "model/HotelReservation.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "util/FileUtil.h"
#include "util/EnumToString.h"
#include <string>
#include <unordered_map>

RouteType HotelReservationsPage::getRouteType() { return RouteType::GET; }

std::string HotelReservationsPage::getPath() { return "/hotel/reservations"; }

std::function<void(const httplib::Request &, httplib::Response &)>
HotelReservationsPage::getHandler() {
  return [&](const httplib::Request &req, httplib::Response &res) {
    PageBuilder pageBuilder;
    pageBuilder.withTemplate("../html/hotel/reservations.html");

    std::unordered_map<std::string, std::string> htmlInserts;
    std::unordered_map<std::string, std::string> replacements;
    using namespace std::chrono;
    std::unordered_map<long, HotelReservation> reservations =
        hotelReservationRepository->findAll();
    selected = HotelReservation{};

    std::string makeReservationLink = "/hotel/make_reservation";
    replacements["makeReservationLink"] = makeReservationLink;
    htmlInserts["reservationDetails"] = R"(
        <div class="border rounded-3 p-3 h-100
                    d-flex align-items-center
                    justify-content-center">

            <h5 class="text-muted text-center">
                Selecteer een reservering
            </h5>

        </div>
    )";
    if (req.has_param("bookingNumber")) {
      int bookingNumber = std::stoi(req.get_param_value("bookingNumber"));

      selected = reservations[bookingNumber];

      if (selected.bookingNumber != 0) {
        htmlInserts["reservationDetails"] = MolvenoUtil::getStringFromFile(
            "../html/hotel/reservationdetails.html");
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
            std::format("{:%d-%m-%Y}", selected.startDate);
        replacements["endDate"] = std::format("{:%d-%m-%Y}", selected.endDate);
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
      }
    }
    std::string tableHtml = getTable(reservations);
    htmlInserts["table"] =  tableHtml;
    htmlInserts["navbar"] =
        MolvenoUtil::getStringFromFile("../html/navigationBar.html");
    pageBuilder.fillPlaceHolders(htmlInserts).fillPlaceHolders(replacements);
    res.set_content(pageBuilder.build(), "text/html");
  };
}

std::string HotelReservationsPage::getTable(
    const std::unordered_map<long, HotelReservation> &hotelReservations) {
  TableBuilder tableBuilder;
  std::vector<std::string> headers = {"Nummer", "Startdatum", "Einddatum",
                                      "Naam", "Kamers"};
  std::vector<std::vector<std::string>> data;

  for (const auto &reservation : hotelReservations) {
    std::string roomNumbers;
    for (const auto &room : reservation.second.roomList) {
      if (!roomNumbers.empty()) {
        roomNumbers += ", ";
      }
      roomNumbers += std::to_string(room);
    }
    auto formatDate = [](std::chrono::year_month_day date) {
      return std::format("{:%d-%m-%Y}", date);
    };
    Guest guest =
        JSONGuestRepository{}.findByGuestId(reservation.second.contactGuestID);
    data.push_back({std::to_string(reservation.second.bookingNumber),
                    formatDate(reservation.second.startDate),
                    formatDate(reservation.second.endDate),
                    guest.firstName + " " + guest.surname,
                    roomNumbers.length() > 0 ? roomNumbers : "Geen kamers"});
  }
  std::vector<std::string> selectedRows;
  if (selected.bookingNumber != 0) {
    selectedRows.push_back(std::to_string(selected.bookingNumber));
  }
  tableBuilder.withHeaders(headers)
      .withData(data)
      .withRowLinks(getPath() + "?bookingNumber=")
      .withSelectedRows(selectedRows);
  return "<table class=\"table\">" + tableBuilder.build() + "</table>";
}

std::string HotelReservationsPage::getRoomsTable(const std::vector<HotelRoom> &rooms) {
  TableBuilder tableBuilder;
  std::vector<std::string> headers = {"nr", "type", "aantal gasten"};
  std::vector<std::vector<std::string>> data;
  for (const auto &room : rooms) {

    data.push_back({std::to_string(room.roomNum), EnumToString::getRoomTypeString(room.roomType), std::to_string(room.guestNum)});
  }
  return "<table class=\"table\">" + tableBuilder.withHeaders(headers).withData(data).build() + "</table>";
}