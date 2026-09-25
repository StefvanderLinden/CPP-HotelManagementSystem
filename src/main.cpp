#include <vector>

#include "business/Routes/post/HotelDeleteRoomPost.h"
#include "httplib.h"

#include "business/routes/IRoute.h"
#include "business/routes/get/HotelMakeReservationPage.h"
#include "business/routes/get/HotelEditReservationPage.h"
#include "business/routes/get/HotelReservationsPage.h"
#include "business/routes/get/hotelRoomsPage.h"
#include "business/routes/get/elements/HotelRoomsSelection.h"
#include "business/routes/post/HotelMakeReservationPost.h"
#include "business/routes/post/HotelEditReservationPost.h"
#include "business/Routes/post/HotelDeleteReservationPost.h"
#include "business/routes/get/RestaurantMakeReservationPage.h"
#include "business/Routes/get/RestaurantEditReservationPage.h"
#include "business/routes/get/RestaurantReservationsPage.h"
#include "business/Routes/get/elements/RestaurantInsideTablesSelection.h"
#include "business/Routes/get/elements/RestaurantOutsideTablesSelection.h"
#include "business/routes/get/elements/RestaurantReservationTable.h"
#include "business/routes/get/elements/RestaurantReservationDetails.h"
#include "business/routes/post/RestaurantMakeReservationPost.h"
#include "business/routes/post/RestaurantEditReservationPost.h"
#include "business/Routes/get/RestaurantDashboardPage.h"
#include "business/routes/get/elements/restaurant/RestaurantInsideReservationsDayTable.h"
#include "business/routes/get/elements/restaurant/RestaurantOutsideReservationsDayTable.h"
#include "business/routes/get/restaurant/RestaurantGetReservationJson.h"
#include "business/routes/post/RestaurantDeleteReservationPost.h"
#include "business/Routes/get/GuestOverviewPage.h"
#include "business/Routes/get/elements/GuestTable.h"
#include "business/Routes/get/elements/GuestDetails.h"
#include "business/Routes/post/DeleteGuestPost.h"
#include "business/Routes/get/NewGuestPage.h"
#include "business/Routes/post/NewGuestPost.h"
#include "business/Routes/get/EditGuestPage.h"
#include "business/Routes/post/EditGuestPost.h"
#include "business/routes/get/HomePage.h"
#include "business/routes/get/management/ManagementPage.h"
#include "business/routes/get/management/AccountsElement.h"
#include "business/routes/get/management/LogElement.h"
#include "business/routes/post/management/DeleteAccountPost.h"
#include "business/routes/post/management/EditAccountPost.h"
#include "business/routes/get/management/AccountListElements.h"
#include "business/routes/post/management/MakeAccountPost.h"

#include "business/Routes/get/assets/ImageLogo.h"

int main() {
    // make list with all routes
    std::vector<std::unique_ptr<IRoute>> routes = {};
    routes.push_back(std::make_unique<HotelReservationsPage>());// /hotel/reservations
    routes.push_back(std::make_unique<HotelReservationTable>());// /hotel/reservations/elements/table
    routes.push_back(std::make_unique<HotelReservationDetails>());// /hotel/reservations/elements/details
    routes.push_back(std::make_unique<HotelRoomsPage>());// /hotel/rooms
    routes.push_back(std::make_unique<HotelRoomsTable>());// /hotel/rooms/elements/table
    routes.push_back(std::make_unique<HotelRoomDetails>());// /hotel/rooms/elements/details
    routes.push_back(std::make_unique<HotelMakeReservationPage>());// /hotel/make_reservation
    routes.push_back(std::make_unique<HotelEditReservationPage>());// /hotel/edit_reservation
    routes.push_back(std::make_unique<HotelRoomsSelection>()); // /hotel/make_reservation/hotelrooms_table
    routes.push_back(std::make_unique<HotelMakeReservationPost>());// /post/hotel/make_reservation
    routes.push_back(std::make_unique<HotelEditReservationPost>());// /post/hotel/edit_reservation
    routes.push_back(std::make_unique<HotelDeleteReservationPost>());// /post/hotel/delete_reservation
    routes.push_back(std::make_unique<HotelDeleteRoomPost>()); // //post/hotel/delete_room
    routes.push_back(std::make_unique<RestaurantMakeReservationPage>());// /restaurant/make_reservation
    routes.push_back(std::make_unique<RestaurantEditReservationPage>()); // /restaurant/edit_reservation
    routes.push_back(std::make_unique<RestaurantReservationsPage>());// /restaurant/reservations
    routes.push_back(std::make_unique<RestaurantReservationTable>());// /restaurant/reservations/elements/table
    routes.push_back(std::make_unique<RestaurantReservationDetails>());// /restaurant/reservations/elements/details
    routes.push_back(std::make_unique<RestaurantMakeReservationPost>());// /post/restaurant/make_reservation
    routes.push_back(std::make_unique<RestaurantEditReservationPost>());// post/restaurant/edit_reservation
    routes.push_back(std::make_unique<RestaurantDeleteReservationPost>());// post/restaurant/delete_reservation
    routes.push_back(std::make_unique<RestaurantInsideTablesSelection>());// /restaurant/make_reservation/inside_tables
    routes.push_back(std::make_unique<RestaurantOutsideTablesSelection>());// /restaurant/make_reservation/outside_tables
    routes.push_back(std::make_unique<ManagementPage>());// /management
    routes.push_back(std::make_unique<AccountsElement>());// /management/accounts
    routes.push_back(std::make_unique<LogElement>());// /management/log
    routes.push_back(std::make_unique<RestaurantDashboardPage>());// /restaurant/dashboard
    routes.push_back(std::make_unique<RestaurantInsideReservationsDayTable>());// /restaurant/dashboard/inside_tables
    routes.push_back(std::make_unique<RestaurantOutsideReservationsDayTable>());// /restaurant/dashboard/outside_tables
    routes.push_back(std::make_unique<RestaurantGetReservationJson>());// /restaurant/get_reservation_json
    routes.push_back(std::make_unique<DeleteAccountPost>());// /post/management/delete_account
    routes.push_back(std::make_unique<EditAccountPost>());// /post/management/edit_account
    routes.push_back(std::make_unique<AccountListElements>());// /get/management/accountlist
    routes.push_back(std::make_unique<MakeAccountPost>());// /post/management/make_account
    routes.push_back(std::make_unique<GuestOverviewPage>());// /guests/overview
    routes.push_back(std::make_unique<GuestTable>());// /guests/overview/elements/table
    routes.push_back(std::make_unique<GuestDetails>());// /guests/overview/elements/details
    routes.push_back(std::make_unique<DeleteGuestPost>());// /post/guests/delete_guest
    routes.push_back(std::make_unique<NewGuestPage>());// /guests/new_guest
    routes.push_back(std::make_unique<NewGuestPost>());// /post/guests/new_guest
    routes.push_back(std::make_unique<EditGuestPage>());// /guests/edit_guest
    routes.push_back(std::make_unique<EditGuestPost>());// /post/guests/edit_guest
    routes.push_back(std::make_unique<HomePage>());// /home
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

    std::cout<< "App running on http://localhost:8080/home";
    // open server on localhost:8080
    svr.listen("0.0.0.0", 8080);
}