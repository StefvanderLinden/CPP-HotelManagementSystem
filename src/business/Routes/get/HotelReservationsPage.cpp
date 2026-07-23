#include "business/routes/get/HotelReservationsPage.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "data/JSONGuestRepository.h"
#include "util/FileUtil.h"
#include "util/GuestEnumToString.h"
#include <string>

RouteType HotelReservationsPage::getRouteType() { return RouteType::GET; }

std::string HotelReservationsPage::getPath() { return "/hotel/reservations"; }

std::function<void(const httplib::Request &, httplib::Response &)>
HotelReservationsPage::getHandler() {
  return [&](const httplib::Request &req, httplib::Response &res) {
    PageBuilder pageBuilder;
    pageBuilder.withTemplate("../html/hotel/reservations.html");
    std::unordered_map<std::string, std::string> replacements;
    std::vector<HotelReservation>
        reservations /* = hotelReservationRepository->findAll()*/;
    std::string tableHtml = getTable(reservations);
    replacements["table"] = tableHtml;
    std::string makeReservationLink = "/hotel/make_reservation";
    replacements["makeReservationLink"] = makeReservationLink;
    replacements["reservationDetails"] = R"(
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

      HotelReservation selected /*=
          hotelReservationRepository
              ->findByBookingNumber(bookingNumber)*/
          ;
      
      if (selected.bookingNumber != 0) {
        replacements["reservationDetails"] = MolvenoUtil::getStringFromFile(
            "../html/hotel/reservationdetails.html");
        Guest guest = JSONGuestRepository{}.findByGuestId(selected.contactGuestID);
        replacements["mailAddress"] = guest.mailAddress;
        replacements["phoneNum"] = guest.phoneNum;
        replacements["numberOfGuests"] =
            std::to_string(selected.numberOfGuests);
        replacements["paid"] = selected.isPaid ? "Ja" : "Nee";
        replacements["hasBreakfast"] = selected.hasBreakfast ? "Ja" : "Nee";
        replacements["paymentMethod"] =
            GuestEnums::getPaymentMethodString(selected.paymentMethod);
        replacements["bookingNumber"] = std::to_string(selected.bookingNumber);
        replacements["startDate"] =
            std::format("{:%Y-%m-%d}", selected.startDate);
        replacements["endDate"] = std::format("{:%Y-%m-%d}", selected.endDate);
        replacements["firstName"] = guest.firstName;
        replacements["surname"] = guest.surname;
        replacements["comments"] =
            selected.comments.empty() ? "Geen opmerkingen" : selected.comments;
        replacements["rooms"] = [&]() {
          std::string roomNumbers;
          for (const auto &room : selected.roomList) {
            if (!roomNumbers.empty()) {
              roomNumbers += ", ";
            }
            roomNumbers += std::to_string(room);
          }
          return roomNumbers.empty() ? "Geen kamers" : roomNumbers;
        }();
      }
    }
    pageBuilder.fillPlaceHolders(replacements);
    res.set_content(pageBuilder.build(), "text/html");
  };
}

std::string HotelReservationsPage::getTable(
    const std::vector<HotelReservation> hotelReservations) {
  TableBuilder tableBuilder;
  std::vector<std::string> headers = {"Nummer", "Startdatum", "Einddatum",
                                      "Naam", "Kamers"};
  std::vector<std::vector<std::string>> data;

  for (const auto &reservation : hotelReservations) {
    std::string roomNumbers;
    for (const auto &room : reservation.roomList) {
      if (!roomNumbers.empty()) {
        roomNumbers += ", ";
      }
      roomNumbers += std::to_string(room);
    }
    auto formatDate = [](std::chrono::year_month_day date) {
      return std::format("{:%Y-%m-%d}", date);
    };
    Guest guest = JSONGuestRepository{}.findByGuestId(reservation.contactGuestID);
    data.push_back(
        {std::to_string(reservation.bookingNumber),
         formatDate(reservation.startDate), formatDate(reservation.endDate),
         guest.firstName + " " + guest.surname,
         roomNumbers.length() > 0 ? roomNumbers : "Geen kamers"});
  }

  tableBuilder.withHeaders(headers).withData(data).withRowLinks(
      getPath() + "?bookingNumber=");
  return "<table class=\"table\">" + tableBuilder.build() + "</table>";
}