
#include "business/Routes/get/elements/HotelRoomsTable.h"
#include "model/HotelRoom.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "util/EnumToString.h"

RouteType HotelRoomsTable::getRouteType() { return RouteType::GET; }

std::string HotelRoomsTable::getPath() {
  return "/hotel/rooms/elements/table";
}

std::function<void(const httplib::Request &, httplib::Response &)>
HotelRoomsTable::getHandler() {
  return [&](const httplib::Request &req, httplib::Response &res) {
    int selected = -1;
    int sortColumn = 0;
    bool ascending = false;

    if (req.has_param("selected")) {
      selected = std::stoi(req.get_param_value("selected"));
    }
    auto rooms = hotelRoomRepository->findAll();
    if (req.has_param("search")) {
      rooms =
          filterRooms(req.get_param_value("search"), rooms);
    }
    if (req.has_param("sortColumn")) {
    sortColumn = std::stoi(req.get_param_value("sortColumn"));
}

if (req.has_param("ascending")) {
    ascending = req.get_param_value("ascending") == "true";
}
    res.set_content(
        getTable(rooms, selected, "/hotel/rooms?selected=", sortColumn, ascending),
        "text/html");
  };
}

std::string HotelRoomsTable::getTable(
    const std::unordered_map<int, HotelRoom> &hotelRooms,
    int selected, const std::string &rowLinkPath, int sortColumn, bool ascending) {
  TableBuilder tableBuilder;
  std::vector<std::string> headers = {"Nummer", "Status", "Aantal gasten",
                                      "Prijs PPPN", "Type"};
  std::vector<std::vector<std::string>> data;
  auto toEuros = [](double value) {
        std::ostringstream stream;
        stream << "€" << std::fixed << std::setprecision(2) << value;
        return stream.str();
    };

  for (const auto &room : hotelRooms) {
    std::vector<std::string> row;
    row.push_back(std::to_string(room.second.roomNum));
    row.push_back(EnumToString::getRoomStatusString(room.second.roomstatus));
    row.push_back(std::to_string(room.second.guestNum));
    row.push_back(toEuros(room.second.costPPPN));
    row.push_back(EnumToString::getRoomTypeString(room.second.roomType));
    data.push_back(row);
  }
  std::vector<std::string> selectedRows;

  if (selected != -1) {
    selectedRows.push_back(std::to_string(selected));
  }
  tableBuilder.withHeaders(headers)
      .withData(data)
      .withRowClick("selectRoom")
      .withSelectedRows(selectedRows)
      .withColumnSorting({headers[0], headers[1], headers[2], headers[3]})
      .sortByColumn(sortColumn, ascending);
  return "<table class=\"table\">" + tableBuilder.build() + "</table>";
}

std::unordered_map<int, HotelRoom> HotelRoomsTable::filterRooms(
    std::string filter,
    std::unordered_map<int, HotelRoom> rooms) {
  std::unordered_map<int, HotelRoom> newRooms;
  auto regexSearch = [](const std::string &pattern, const std::string &text) {
    try {
      return std::regex_search(text, std::regex(pattern));
    } catch (const std::regex_error &) {
      return false;
    }
  };
  bool isANumber = regexSearch("^[0-9]+$", filter);
  if (isANumber) {
    for (auto room : rooms) {
      if (regexSearch(filter, std::to_string(room.first))) {
        newRooms[room.first] = room.second;
      }
    }
  } else {
    for (auto room : rooms) {
      if (regexSearch(toLower(filter),
                      toLower(EnumToString::getRoomTypeString(room.second.roomType))) ||
                    regexSearch(toLower(filter),
                      toLower(EnumToString::getRoomStatusString(room.second.roomstatus)))) {
        newRooms[room.first] = room.second;
      }
    }
  }
  return newRooms;
}

std::string HotelRoomsTable::toLower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(),
                 [](unsigned char c) { return std::tolower(c); });
  return s;
}
