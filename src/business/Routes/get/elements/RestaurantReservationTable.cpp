#include "business/Routes/get/elements/RestaurantReservationTable.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "util/FormatUtil.h"

RouteType RestaurantReservationTable::getRouteType()
{
    return RouteType::GET;
}

std::string RestaurantReservationTable::getPath()
{
    return "/restaurant/reservations/elements/table";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantReservationTable::getHandler()
{
    return [&](const httplib::Request &req, httplib::Response &res) {
        int selected = -1;
        int sortColumn = -1;
        bool ascending = false;
        if (req.has_param("selected")) {
            selected = std::stoi(req.get_param_value("selected"));
        }
        auto reservations = JSONRestaurantReservationRepository{}.findAll();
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
        res.set_content(
            getTable(reservations, selected, "/restaurant/reservations?selected=", sortColumn, ascending),
            "text/html");
    };
}

std::string RestaurantReservationTable::getTable(
    const std::unordered_map<long, RestaurantReservation> &restaurantReservations,
    int selected, const std::string &rowLinkPath, int sortColumn, bool ascending)
{
    TableBuilder tableBuilder;
    std::vector<std::string> headers = {"Nummer", "Starttijd", "Eindtijd", "Datum", "Naam", "Aantal gasten"};
    std::vector<std::vector<std::string>> data;

    for (const auto &reservation : restaurantReservations) {
        auto formatDate = [](std::chrono::year_month_day date) {
            return std::format("{:%d-%m-%Y}", date);
        };
        data.push_back({std::to_string(reservation.second.id),
                        std::format("{:%H:%M}", reservation.second.startTime),
                        std::format("{:%H:%M}", reservation.second.endTime),
                        formatDate(reservation.second.date),
                        reservation.second.name,
                        std::to_string(reservation.second.numberOfGuests)});
    }
    std::vector<std::string> selectedRows;

    if (selected != -1) {
        selectedRows.push_back(std::to_string(selected));
    }

    tableBuilder.withHeaders(headers)
        .withData(data)
        .withRowClick("selectReservation")
        .withSelectedRows(selectedRows)
        .withColumnSorting({headers[0], headers[1], headers[2], headers[3], headers[4]}) // welke headers zijn sorteerbaar
        .sortByColumn(sortColumn, ascending);
    return "<table class=\"table\">" + tableBuilder.build() + "</table>";
}

std::unordered_map<long, RestaurantReservation> RestaurantReservationTable::filterReservations(std::string filter, std::unordered_map<long, RestaurantReservation> reservations)
{
    std::unordered_map<long, RestaurantReservation> filteredReservations;
  auto regexSearch = [](const std::string &pattern, const std::string &text) {
    try {
      return std::regex_search(text, std::regex(pattern));
    } catch (const std::regex_error &) {
      return false;
    }
  };
  bool isANumber = regexSearch("^[0-9]+$", filter);
  if (isANumber) {  // if the filter is a number
    for (auto res : reservations) {
      if (regexSearch(filter, std::to_string(res.first))) {
        filteredReservations[res.first] = res.second;
      }
    }
  } else {
    for (auto res : reservations) {
      std::string guestName = res.second.name;
      if (MolvenoUtil::toLower(guestName).find(MolvenoUtil::toLower(filter)) != std::string::npos) {
        filteredReservations[res.first] = res.second;
      }
    }
  }
  return filteredReservations;
}
