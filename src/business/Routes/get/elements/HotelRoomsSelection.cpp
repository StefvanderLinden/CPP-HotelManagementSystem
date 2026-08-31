#include "business/routes/get/elements/HotelRoomsSelection.h"
#include "util/FormatUtil.h"
#include "business/hotel/HotelService.h"

RouteType HotelRoomsSelection::getRouteType()
{
    return RouteType::GET;
}

std::string HotelRoomsSelection::getPath()
{
    return "/hotel/make_reservation/hotelrooms_table";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelRoomsSelection::getHandler()
{
    return [](const auto& req, auto& res) {
        // Http request handling
        
        // get startDate and endDate from path parameters
        if (req.has_param("selected_start_date") && req.has_param("selected_end_date")) {
            std::string startDateString =  req.get_param_value("selected_start_date");
            std::string endDateString = req.get_param_value("selected_end_date");
            int reservationToExclude = std::stoi(req.get_param_value("excludingreservation"));
            
            auto startDate = MolvenoUtil::stringToYearMonthDay(startDateString);
            auto endDate = MolvenoUtil::stringToYearMonthDay(endDateString);
            
            // get HotelRooms list with availability on those dates
            auto freeRooms = HotelService{}.getAvailableHotelRoomsDuring(startDate, endDate, reservationToExclude);
            
            // convert that list into a table
            auto htmlTable = HotelService{}.getHtmlTableFromHotelrooms(freeRooms);
            
            // add that table to body response
            res.set_content(htmlTable, "text/html");
        } else {
            std::cerr << "couldnt find start or end date in path params";
        }
    };
}
