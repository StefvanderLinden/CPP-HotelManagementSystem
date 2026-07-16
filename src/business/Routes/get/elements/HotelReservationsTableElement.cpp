#include "business/routes/get/elements/HotelReservationsTableElement.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include <string>

RouteType HotelReservationsTableElement::getRouteType()
{
    return RouteType::GET;
}

std::string HotelReservationsTableElement::getPath()
{
    return "/get_element/hotel_reservations_table";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelReservationsTableElement::getHandler()
{
    return [](const httplib::Request& req, httplib::Response& res) {
        // Http request handling
    };
}

std::string HotelReservationsTableElement::getTable(const std::vector<HotelReservation> hotelReservations) {
    TableBuilder tableBuilder;
    std::vector<std::string> headers = {"Nummer", "Startdatum", "Einddatum", "Naam", "Kamers"};
    std::vector<std::vector<std::string>> data;

    for (const auto& reservation : hotelReservations) {
        std::string roomNumbers;
        for (const auto& room : reservation.roomList) {
            if (!roomNumbers.empty()) {
                roomNumbers += ", ";
            }
            roomNumbers += std::to_string(room.roomNum);
        }
        auto formatDate = [](std::chrono::year_month_day date) {
            return std::format("{:%Y-%m-%d}", date);
        };
        data.push_back({
            std::to_string(reservation.bookingNumber),
            formatDate(reservation.startDate),
            formatDate(reservation.endDate),
            reservation.contact.firstName + " " + reservation.contact.surname,
            roomNumbers.length() > 0 ? roomNumbers : "Geen kamers"
        });
    }

    tableBuilder.withHeaders(headers).withData(data);
    return tableBuilder.build();
}
