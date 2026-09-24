#include "business/Routes/get/HotelEditReservationPage.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/FileUtil.h"
#include "util/JSONUtil.h"
#include "data/JSONHotelReservationRepository.h"

using json = nlohmann::json;

RouteType HotelEditReservationPage::getRouteType()
{
    return RouteType::GET;
}

std::string HotelEditReservationPage::getPath()
{
    return "/hotel/edit_reservation";
}

std::function<void(const httplib::Request &, httplib::Response &)> HotelEditReservationPage::getHandler()
{
    return [](const auto& req, auto& res){
        // Http request handling

        // Get reservation form html from file
        std::string html = PageBuilder()
            .withTemplate("../html/hotel/make_reservation.html")
            .fillPlaceHolders({
                {"navbar", MolvenoUtil::getStringFromFile("../html/navigationBar.html")}, 
                {"password_modal", MolvenoUtil::getStringFromFile("../html/passwordmodal.html")}
            })
            .build();
        html += "<script>";

        std::string reservationJson;
        
                if (req.has_param("bookingNumber")) {
                    int bookingNumber = std::stoi(req.get_param_value("bookingNumber"));
                    
                    auto selectedReservation = JSONHotelReservationRepository{}.findByBookingNumber(bookingNumber);

                    reservationJson = MolvenoUtil::hotelReservationToJSON(selectedReservation).dump();
                }

        // add json object: reservation_data with data that has to be filled in
        html += "\n const reservation_data = " + reservationJson + ";\n";
        html += MolvenoUtil::getStringFromFile("../html/hotel/edit_reservation.js");
        html += "</script>";

        res.set_content(html, "text/html");
    };
}
