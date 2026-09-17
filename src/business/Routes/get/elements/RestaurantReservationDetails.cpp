#include "business/Routes/get/elements/RestaurantReservationDetails.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "model/RestaurantReservation.h"
#include "data/JSONRestaurantReservationRepository.h"

RouteType RestaurantReservationDetails::getRouteType()
{
    return RouteType::GET;
}

std::string RestaurantReservationDetails::getPath()
{
    return "/restaurant/reservations/elements/details";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantReservationDetails::getHandler()
{
    return [&](const httplib::Request &req, httplib::Response &res) {
    int bookingNumber = std::stoi(req.get_param_value("bookingNumber"));

    res.set_content(getDetails(bookingNumber), "text/html");
  };
}

std::string RestaurantReservationDetails::getDetails(int bookingNumber)
{
    RestaurantReservation selected = JSONRestaurantReservationRepository{}.findById(bookingNumber);
    PageBuilder pageBuilder;
    std::unordered_map<std::string, std::string> replacements;
    replacements["bookingNumber"] = std::to_string(selected.id);
    replacements["name"] = selected.name;
    replacements["date"] = std::format("{:%Y-%m-%d}", selected.date);
    replacements["startTime"] = std::format("{:%H:%M}", selected.startTime);
    replacements["endTime"] = std::format("{:%H:%M}", selected.endTime);
    replacements["numberOfGuests"] = std::to_string(selected.numberOfGuests);
    replacements["isHotelGuest"] = (selected.isHotelGuest) ? "Ja" : "Nee";
    // convert tableList to string
    std::stringstream ss;
    for (size_t i = 0; i < selected.tableList.size(); ++i) {
        if (i != 0) {
            ss << ", "; // Add delimiter before everything except the first item
        }
        ss << selected.tableList[i];
    }
    replacements["tables"] = ss.str();
    replacements["diet"] = selected.diet.empty() ? "Geen" : selected.diet;
    replacements["comments"] =
        selected.comments.empty() ? "Geen opmerkingen" : selected.comments;
    
    return pageBuilder.withTemplate("../html/restaurant/restaurant_reservationdetails.html")
        .fillPlaceHolders(replacements)
        .build();
}
