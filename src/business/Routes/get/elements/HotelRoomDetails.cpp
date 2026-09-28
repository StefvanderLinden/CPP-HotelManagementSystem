#include "business/Routes/get/elements/HotelRoomDetails.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/EnumToString.h"
#include <unordered_map>

RouteType HotelRoomDetails::getRouteType() { return RouteType::GET; }

std::string HotelRoomDetails::getPath() {
  return "/hotel/rooms/elements/details";
}

std::function<void(const httplib::Request &, httplib::Response &)>
HotelRoomDetails::getHandler() {

  return [&](const httplib::Request &req, httplib::Response &res) {
    int roomNumber = std::stoi(req.get_param_value("roomNumber"));

    res.set_content(getDetails(roomNumber), "text/html");
  };
}

std::string HotelRoomDetails::getDetails(int roomNumber) {
  HotelRoom selected =
      hotelRoomRepository->findByRoomNumber(roomNumber);
  PageBuilder pageBuilder;
  std::unordered_map<std::string, std::string> replacements;
    replacements["roomNumber"] = std::to_string(selected.roomNum);
    replacements["roomStatus"] = EnumToString::getRoomStatusString(selected.roomstatus);
    replacements["guestCount"] = std::to_string(selected.guestNum);
    auto toEuros = [](double value) {
        std::ostringstream stream;
        stream << "€" << std::fixed << std::setprecision(2) << value;
        return stream.str();
    };
    replacements["pricePPPN"] = toEuros(selected.costPPPN);
    replacements["roomType"] = EnumToString::getRoomTypeString(selected.roomType);
    replacements["hasTV"] = selected.hasTV ? "" : "<p>- TV</p>";
    replacements["hasMiniBar"] = selected.hasMiniBar ? "" : "<p>- Minibar</p>";
    replacements["hasSauna"] = selected.hasSauna ? "" : "<p>- Sauna</p>";
    replacements["hasChildBed"] = selected.hasChildBed ? "" : "<p>- Kinderbed</p>";
    std::string bedTypesString;
  int sing = 0;
  int doub = 0;
  int unkn = 0;
  for (const auto &bedType : selected.bedList) {
    if (bedType == BedType::SINGLE) {
      sing++;
    } else if (bedType == BedType::DOUBLE) {
      doub++;
    } else {
      unkn++;
    }
  }
  if (sing > 0) {
    bedTypesString += "<p>- " + std::to_string(sing) + "x single</p>";
  }
  if (doub > 0) {
    bedTypesString += "<p>- " + std::to_string(doub) + "x double</p>";
  }
  if (unkn > 0) {
    bedTypesString += "<p>- " + std::to_string(unkn) + "x onbekend</p>";
  }
  replacements["bedTypes"] = bedTypesString;
    replacements["comments"] = selected.comments.empty() ? "<p>Geen opmerkingen</p>" : selected.comments;
  
  return pageBuilder.withTemplate("../html/hotel/HotelRoomDetails.html")
      .fillPlaceHolders(replacements)
      .build();
}