#include <vector>

#include "httplib.h"

#include "model/hotelroom.h"
#include "business/routes/IRoute.h"
#include "business/routes/get/HotelMakeReservationPage.h"
#include "business/routes/get/HotelReservationsPage.h"
#include "business/routes/get/elements/HotelReservationsTableElement.h"
#include "business/routes/post/HotelMakeReservationPost.h"
#include "business/Routes/get/assets/ImageLogo.h"
#include "data/JSONGuestRepository.h"

int main() {
    JSONGuestRepository jsonGuestRepository;
    std::cout << jsonGuestRepository.getNewId();

    // make list with all routes
    std::vector<std::unique_ptr<IRoute>> routes = {};
    routes.push_back(std::make_unique<HotelReservationsPage>());// /hotel/reservations
    routes.push_back(std::make_unique<HotelMakeReservationPage>());// /hotel/make_reservation
    routes.push_back(std::make_unique<HotelReservationsTableElement>());// /get_element/hotel_reservations_table
    routes.push_back(std::make_unique<HotelMakeReservationPost>());// //post/hotel/make_reservation
    routes.push_back(std::make_unique<ImageLogo>());// //assets/logo

    // instantiate http server
    httplib::Server svr;

    // add routes to server
    for (const auto& route : routes) {
        // add correct route based on type
        switch (route->getRouteType())
        {
        case RouteType::GET:
            svr.Get(route->getPath(), route->getHandler());
            break;
        case RouteType::POST:
            svr.Post(route->getPath(), route->getHandler());
            break;
        }
    }

    // open server on localhost:8080
    svr.listen("0.0.0.0", 8080);
}