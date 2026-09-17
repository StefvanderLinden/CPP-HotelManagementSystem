
#include "business/Routes/get/elements/HotelReservationTable.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "util/FormatUtil.h"

RouteType HotelReservationTable::getRouteType() { return RouteType::GET; }

std::string HotelReservationTable::getPath() {
  return "/hotel/reservations/elements/table";
}

std::function<void(const httplib::Request &, httplib::Response &)>
HotelReservationTable::getHandler() {
  return [&](const httplib::Request &req, httplib::Response &res) {
    int selected = -1;
    int sortColumn = -1;
    bool ascending = false;
    std::chrono::year_month_day searchDate{};

    if (req.has_param("selected")) {
      selected = std::stoi(req.get_param_value("selected"));
    }
    auto reservations = hotelReservationRepository->findAll();
    if (req.has_param("search")) {
      reservations =
          filterReservations(req.get_param_value("search"), reservations);
    }
    if (req.has_param("sortColumn")) {
      sortColumn = std::stoi(req.get_param_value("sortColumn"));
    }

    if (req.has_param("ascending")) {
      ascending = req.get_param_value("ascending") == "true";
    }

    if (req.has_param("searchDate")){
      searchDate = MolvenoUtil::stringToYearMonthDay(req.get_param_value("searchDate"));
      if(searchDate.ok()){
        reservations = filterByDate(searchDate, reservations);
      }
    }
    res.set_content(
        getTable(reservations, selected, "/hotel/reservations?selected=", sortColumn, ascending, searchDate),
        "text/html");
  };
}

std::string HotelReservationTable::getTable(
    const std::unordered_map<long, HotelReservation> &hotelReservations,
    int selected, const std::string &rowLinkPath, int sortColumn, bool ascending, std::chrono::year_month_day searchDate) {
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
        guestRepository->findByGuestId(reservation.second.contactGuestID);
    data.push_back({std::to_string(reservation.second.bookingNumber),
                    formatDate(reservation.second.startDate),
                    formatDate(reservation.second.endDate),
                    guest.firstName + " " + guest.surname,
                    roomNumbers.length() > 0 ? roomNumbers : "Geen kamers"});
  }
  std::vector<std::string> selectedRows;

  if (selected != -1) {
    selectedRows.push_back(std::to_string(selected));
  }
  tableBuilder.withHeaders(headers)
      .withData(data)
      .withRowClick("selectReservation")
      .withSelectedRows(selectedRows)
      .withColumnSorting({headers[0], headers[1], headers[2], headers[3]})
      .sortByColumn(sortColumn, ascending)
      .searchByDate(1, searchDate);
  return "<table class=\"table\">" + tableBuilder.build() + "</table>";
}

std::unordered_map<long, HotelReservation> HotelReservationTable::filterReservations(
    std::string filter,
    std::unordered_map<long, HotelReservation> reservations) {
  std::unordered_map<long, HotelReservation> newRes;
  auto regexSearch = [](const std::string &pattern, const std::string &text) {
    try {
      return std::regex_search(text, std::regex(pattern));
    } catch (const std::regex_error &) {
      return false;
    }
  };
  bool isANumber = regexSearch("^[0-9]+$", filter);
  if (isANumber) {
    for (auto res : reservations) {
      if (regexSearch(filter, std::to_string(res.first))) {
        newRes[res.first] = res.second;
      }
    }
  } else {
    auto guests = guestRepository->findAll();
    for (auto res : reservations) {
      Guest guest = guests[res.second.contactGuestID];
      std::string guestName = guest.firstName + " " + guest.surname;
      if (MolvenoUtil::toLower(guestName).find(MolvenoUtil::toLower(filter)) != std::string::npos) {
        newRes[res.first] = res.second;
      }
    }
  }
  return newRes;
}

std::unordered_map<long, HotelReservation> HotelReservationTable::filterByDate(std::chrono::year_month_day filter,
  std::unordered_map<long, HotelReservation> reservations){

    std::unordered_map<long, HotelReservation> newRes;
    for (auto res : reservations) {
      if(res.second.startDate == filter){
        newRes[res.first] = res.second;
      }
    }
    return newRes;
}
