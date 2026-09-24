#include "business/Routes/get/elements/GuestTable.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "util/FormatUtil.h"

RouteType GuestTable::getRouteType() { return RouteType::GET; }

std::string GuestTable::getPath() {
    return "/guests/overview/elements/table";
}

std::function<void(const httplib::Request &, httplib::Response &)>
GuestTable::getHandler() {
    return [&](const httplib::Request &req, httplib::Response &res) {
        int selected = -1;
        int sortColumn = -1;
        bool ascending = false;

        if (req.has_param("selected")) {
            selected = std::stoi(req.get_param_value("selected"));
        }

        auto guests = guestRepository->findAll();
        if (req.has_param("search")) {
            guests =
                filterGuests(req.get_param_value("search"), guests);
        }

        if (req.has_param("sortColumn")) {
            sortColumn = std::stoi(req.get_param_value("sortColumn"));
        }

        if (req.has_param("ascending")) {
            ascending = req.get_param_value("ascending") == "true";
        }

        res.set_content(
            getTable(guests, selected, "/guests/overview?selected=", sortColumn, ascending),
            "text/html");
    };
}

std::string GuestTable::getTable(
    const std::unordered_map<long, Guest> &guests,
    int selected, const std::string &rowLinkPath, int sortColumn, bool ascending)
    {
    TableBuilder tableBuilder;
    std::vector<std::string> headers = {"ID", "Naam", "Email"};
    std::vector<std::vector<std::string>> data;

    for (const auto &guest : guests) {
        data.push_back({std::to_string(guest.second.id),
                        guest.second.firstName + " " + guest.second.surname,
                        guest.second.mailAddress});
    }

    std::vector<std::string> selectedRows;
    if (selected != -1) {
        selectedRows.push_back(std::to_string(selected));
    }

    tableBuilder.withHeaders(headers)
        .withData(data)
        .withRowClick("selectGuest")
        .withSelectedRows(selectedRows)
        .withColumnSorting({headers[0], headers[1], headers[2]})
        .sortByColumn(sortColumn, ascending);
    return "<table class=\"table\">" + tableBuilder.build() + "</table>";
}

std::unordered_map<long, Guest> GuestTable::filterGuests(
    std::string filter, std::unordered_map<long, Guest> guests)
{
    std::unordered_map<long, Guest> newGuest;
    auto regexSearch = [](const std::string &pattern, const std::string &text) {
        try {
            return std::regex_search(text, std::regex(pattern));
        }
        catch (const std::regex_error &) {
            return false;
        }
    };

    bool isANumber = regexSearch("^[0-9]+$", filter);
    if (isANumber) {
        for (auto guest : guests) {
            if (regexSearch(filter, std::to_string(guest.first))) {
                newGuest[guest.first] = guest.second;
            }
        }
    }
    else {
        for (auto guest : guests) {
            std::string guestName = guest.second.firstName + " " + guest.second.surname;
            if (MolvenoUtil::toLower(guestName).find(MolvenoUtil::toLower(filter)) != std::string::npos) {
                newGuest[guest.first] = guest.second;
            }
            else if (MolvenoUtil::toLower(guest.second.mailAddress).find(MolvenoUtil::toLower(filter)) != std::string::npos) {
                newGuest[guest.first] = guest.second;
            }
            
        }
    }
    return newGuest;
}