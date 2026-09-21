#include "business/routes/get/HotelRoomsPage.h"
#include "model/HotelRoom.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/FileUtil.h"
#include <string>
#include <unordered_map>
 
RouteType HotelRoomsPage::getRouteType() { return RouteType::GET; }

std::string HotelRoomsPage::getPath() { return "/hotel/rooms"; }

std::function<void(const httplib::Request &, httplib::Response &)>
HotelRoomsPage::getHandler() {
  return [&](const httplib::Request &req, httplib::Response &res) {
    PageBuilder pageBuilder;
    pageBuilder.withTemplate("../html/hotel/hotelrooms.html");

    std::unordered_map<std::string, std::string> htmlInserts;
    std::unordered_map<std::string, std::string> replacements;
    using namespace std::chrono;
    auto rooms = hotelRoomRepository->findAll();

    selected = HotelRoom{};
    std::string makeReservationLink = "/hotel/make_reservation";
    replacements["makeReservationLink"] = makeReservationLink;
    htmlInserts["hotelRoomDetails"] = R"(
        <div class="border rounded-3 p-3 h-100
                    d-flex align-items-center
                    justify-content-center">

            <h5 class="text-muted text-center">
                Selecteer een hotelkamer
            </h5>

        </div>
    )";
    std::string tableHtml = table.getTable(
        rooms, -1, "/hotel/rooms?roomNumber=", -1, false);
    htmlInserts["table"] = tableHtml;
    htmlInserts["navbar"] =
        MolvenoUtil::getStringFromFile("../html/navigationBar.html");
    pageBuilder.fillPlaceHolders(htmlInserts).fillPlaceHolders(replacements);
    res.set_content(pageBuilder.build(), "text/html");
  };
}
