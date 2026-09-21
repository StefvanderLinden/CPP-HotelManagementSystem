#include "business/Routes/get/restaurant/RestaurantGetReservationJson.h"
#include "data/JSONRestaurantReservationRepository.h"
#include "util/JSONUtil.h"

RouteType RestaurantGetReservationJson::getRouteType()
{
    return RouteType::GET;
}

std::string RestaurantGetReservationJson::getPath()
{
    return "/restaurant/get_reservation_json";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantGetReservationJson::getHandler()
{
    return [](const auto& req, auto& res){
        // Http request handling

        // Get id from path parameters
        if (req.has_param("id"))
        {
            int id = std::stoi(req.get_param_value("id"));
            
            // Get reservation from database
            auto reservation = JSONRestaurantReservationRepository{}.findById(id);

            // convert that reservation into a json object
            auto reservationJSON = MolvenoUtil::restaurantReservationToJSON(reservation);

            // Return reservation as json
            res.set_content(reservationJSON.dump(), "text/json");
        }
    };
}
