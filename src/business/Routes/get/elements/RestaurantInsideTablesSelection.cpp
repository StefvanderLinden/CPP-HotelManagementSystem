#include "business/routes/get/elements/RestaurantInsideTablesSelection.h"
#include "util/FormatUtil.h"
#include "business/restaurant/RestaurantService.h"

RouteType RestaurantInsideTablesSelection::getRouteType()
{
    return RouteType::GET;
}

std::string RestaurantInsideTablesSelection::getPath()
{
    return "/restaurant/make_reservation/inside_tables";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantInsideTablesSelection::getHandler()
{
    return [](const auto& req, auto& res) {
        // Http request handling
        
        // get startTime and duration from path parameters
        if (req.has_param("selected_date") && req.has_param("selected_start_time") && req.has_param("selected_duration")) {
            std::string dateString = req.get_param_value("selected_date");
            std::string startTimeString =  req.get_param_value("selected_start_time");
            std::string durationString = req.get_param_value("selected_duration");
            int reservationToExclude = std::stoi(req.get_param_value("excludingreservation"));
            
            auto date = MolvenoUtil::stringToYearMonthDay(dateString);
            auto startTime = MolvenoUtil::stringToHourMinute(startTimeString);
            auto endTime = MolvenoUtil::addHoursToTimeLiteral(startTime, std::stod(durationString));
            // get RestaurantTables list with availability on those dates
            auto freeRooms = RestaurantService{}.getAvailableRestaurantInsideTablesDuring(date, startTime, endTime, reservationToExclude);
  
            // convert that list into a table
            auto htmlTable = RestaurantService{}.getHtmlTableFromInsideTables(freeRooms);

            // add that table to body response
            res.set_content(htmlTable, "text/html");
        } else {
            std::cerr << "couldnt find start or end time in path params";
        }
    };
}
