#include "business/routes/get/RestaurantReservationsPage.h"
#include "business/Routes/get/elements/RestaurantReservationTable.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "data/JSONRestaurantReservationRepository.h"
#include "util/FileUtil.h"

RouteType RestaurantReservationsPage::getRouteType()
{
    return RouteType::GET;
}

std::string RestaurantReservationsPage::getPath()
{
    return "/restaurant/reservations";
}

std::function<void(const httplib::Request &, httplib::Response &)> RestaurantReservationsPage::getHandler()
{
    return [&](const auto &req, auto &res)
    {
        PageBuilder pageBuilder;
        pageBuilder.withTemplate("../html/restaurant/reservations_overview.html");

        std::unordered_map<std::string, std::string> htmlInserts;
        std::unordered_map<std::string, std::string> replacements;

        auto reservations = JSONRestaurantReservationRepository{}.findAll();

        auto selected = RestaurantReservation{};

        std::string makeReservationLink = "/restaurant/make_reservation";
        replacements["makeReservationLink"] = makeReservationLink;
        htmlInserts["reservationDetails"] = R"(
            <div class="border rounded-3 p-3 h-100
                        d-flex align-items-center
                        justify-content-center">

                <h5 class="text-muted text-center">
                    Selecteer een reservering
                </h5>

            </div>
        )";

        std::string tableHtml = RestaurantReservationTable{}.getTable(
            reservations, -1, "/restaurant/reservations?bookingNumber=", -1, false);
        htmlInserts["table"] = tableHtml;
        htmlInserts["navbar"] = MolvenoUtil::getStringFromFile("../html/navigationBar.html");
        htmlInserts["password_modal"] = MolvenoUtil::getStringFromFile("../html/passwordmodal.html");
        pageBuilder.fillPlaceHolders(htmlInserts).fillPlaceHolders(replacements);

        res.set_content(pageBuilder.build(), "text/html");
    };
}
