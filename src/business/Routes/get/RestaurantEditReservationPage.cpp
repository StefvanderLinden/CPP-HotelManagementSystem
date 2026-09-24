#include "business/Routes/get/RestaurantEditReservationPage.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/FileUtil.h"
#include "util/JSONUtil.h"
#include "data/JSONRestaurantReservationRepository.h"

RouteType RestaurantEditReservationPage::getRouteType()
{
    return RouteType::GET;
}

std::string RestaurantEditReservationPage::getPath()
{
    return "/restaurant/edit_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantEditReservationPage::getHandler()
{
    return [](const auto& req, auto& res){
        // Http request handling

        // Get reservation form html from file
        std::string html = PageBuilder()
            .withTemplate("../html/restaurant/make_reservation.html")
            .fillPlaceHolders({
                {"navbar", MolvenoUtil::getStringFromFile("../html/navigationBar.html")}, 
                {"password_modal", MolvenoUtil::getStringFromFile("../html/passwordmodal.html")}
            })
            .build();
        html += "<script>";

        std::string reservationJson;
        
                if (req.has_param("bookingNumber")) {
                    int bookingNumber = std::stoi(req.get_param_value("bookingNumber"));
                    
                    auto selectedReservation = JSONRestaurantReservationRepository{}.findById(bookingNumber);

                    reservationJson = MolvenoUtil::restaurantReservationToJSON(selectedReservation).dump();
                }

        // add json object: reservation_data with data that has to be filled in
        html += "\n const reservation_data = " + reservationJson + ";\n";
        html += MolvenoUtil::getStringFromFile("../html/restaurant/edit_reservation.js");
        html += "</script>";

        res.set_content(html, "text/html");
    };
}
