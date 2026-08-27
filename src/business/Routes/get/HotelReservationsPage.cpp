#include "business/routes/get/HotelReservationsPage.h"
#include "model/HotelReservation.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "util/EnumToString.h"
#include "util/FileUtil.h"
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
    auto reservations = hotelReservationRepository->findAll();
    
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
        std::cout << "billie blaasbaas" << std::endl;

      if (selected.bookingNumber != 0) {
        htmlInserts["reservationDetails"] = details.getDetails(selected);
        std::cout << "tony sexofony" << std::endl;
      }
    }
    std::string tableHtml = table.getTable(reservations,-1, "/hotel/reservations?bookingNumber=");
    htmlInserts["table"] = tableHtml;
    htmlInserts["navbar"] =
        MolvenoUtil::getStringFromFile("../html/navigationBar.html");
    pageBuilder.fillPlaceHolders(htmlInserts).fillPlaceHolders(replacements);
    res.set_content(pageBuilder.build(), "text/html");
  };
}


std::string
HotelReservationsPage::getRoomsTable(const std::vector<HotelRoom> &rooms) {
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

