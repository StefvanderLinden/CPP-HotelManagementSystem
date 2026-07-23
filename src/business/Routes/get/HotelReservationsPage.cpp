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

    std::unordered_map<std::string, std::string> htmlInserts;
    std::unordered_map<std::string, std::string> replacements;
    using namespace std::chrono;
    std::vector<HotelReservation> reservations = {
        // Reservation 1: Paid luxury stay
        {.bookingNumber = 1001,
         .numberOfGuests = 2,
         .isPaid = true,
         .hasBreakfast = true,
         .totalPrice = 600.00,
         .paymentMethod = PaymentMethod::CREDIT,
         .startDate = 2026y / August / 1d,
         .endDate = 2026y / August / 5d,
         .contact = {101, IDType::PASSPORT, "Sarah", "Connor",
                     "sarah@example.com", "123 Main St", "+123456789"},
         .roomList = {{2,
                       75.0,
                       101,
                       true,
                       true,
                       true,
                       false,
                       RoomStatus::OCCUPIED,
                       RoomType::LUXURY,
                       RoomView::LAKE,
                       {BedType::DOUBLE},
                       "VIP Guest"}},
         .comments = "Anniversary stay"},
        // Reservation 2: Unpaid budget stay
        {.bookingNumber = 1002,
         .numberOfGuests = 1,
         .isPaid = false,
         .hasBreakfast = false,
         .totalPrice = 150.00,
         .paymentMethod = PaymentMethod::CASH,
         .startDate = 2026y / September / 10d,
         .endDate = 2026y / September / 12d,
         .contact = {102, IDType::ID_CARD, "John", "Doe", "johndoe@example.com",
                     "456 Oak Rd", "+987654321"},
         .roomList = {{1,
                       75.0,
                       202,
                       true,
                       false,
                       false,
                       false,
                       RoomStatus::FREE,
                       RoomType::ECONOMY,
                       RoomView::STANDARD,
                       {BedType::SINGLE},
                       ""}},
         .comments = "Will pay upon arrival"}};

    /* = hotelReservationRepository->findAll()*/;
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

      for (const auto &res : reservations) {
        if (res.bookingNumber == bookingNumber) {
          selected = res;
          break;
        }
      }
      

      if (selected.bookingNumber != 0) {
        htmlInserts["reservationDetails"] = MolvenoUtil::getStringFromFile(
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
    std::string tableHtml = getTable(reservations);
    htmlInserts["table"] = tableHtml;
    pageBuilder.fillPlaceHolders(htmlInserts).fillPlaceHolders(replacements);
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
  std::vector<std::string> selectedRows;
  if (selected.bookingNumber != 0) {
    selectedRows.push_back(std::to_string(selected.bookingNumber));
  }
  tableBuilder.withHeaders(headers).withData(data).withRowLinks(
      getPath() + "?bookingNumber=").withSelectedRows(selectedRows);
  return "<table class=\"table\">" + tableBuilder.build() + "</table>";
}