#include "model/HotelReservationJson.h"
#include "data/JSONGuestRepository.h"
#include "util/FormatUtil.h"
#include "json.hpp"
#include "model/GuestEnums.h"
#include "iostream"
#include <string>
#include "data/JSONHotelReservationRepository.h"
#include <regex>

HotelReservation HotelReservationJson::JSONToHotelReservation(std::string reservation)
{
    try {
        long guestID = 0;
        nlohmann::json resJSON = nlohmann::json::parse(reservation);

        if (resJSON.contains("guestID")) {
            // use guest id from passed reservation json
            guestID = resJSON.at("guestID").get<int>();
        } else if (resJSON["guest_btn"]) {  // if a guest was selected (not newly made)
            std::regex pattern{R"raw(.* .* \((.*)\))raw"};
            std::smatch matches;
            std::string guestData = resJSON["selected_guest"].get<std::string>();
            if(std::regex_search(guestData, matches, pattern)){
                Guest guest = JSONGuestRepository{}.findByGuestEmail(matches[1]);
                guestID = guest.id;
            }
            else{
                std::cout << "guest email not found (" << guestData << ")" << std::endl;
                guestID = -1;
            }
        }
        else
        {
            // make new guest and pass the id to the HotelReservation struct
            guestID = JSONGuestRepository{}.getNewId();
            auto newGuest =  Guest{
                .id = guestID,
                .idType = GuestEnums::getIDType(resJSON["id_type"]),
                .firstName = resJSON["first_name"],
                .surname = resJSON["last_name"],
                .mailAddress = resJSON["email"],
                .homeAddress = resJSON["adress"],
                .phoneNum = resJSON["phone_number"]
            };

            // Save the guest to the repository
            JSONGuestRepository{}.save(newGuest);
        };           

        // if number field is empty initialize to 0
        if (resJSON["guest_amount"] == "") {
            resJSON["guest_amount"] = 0;
        }
        if (resJSON["total_price"] == "") {
            resJSON["total_price"] = 0;
        }

        // // format rooms to int vector
        // std::vector<int> roomsFormatted;
        // auto roomStrings = resJSON["rooms"];

        // for (std::string room : roomStrings){
        //     std::erase(room, '.');
        //     roomsFormatted.emplace_back(std::stoi(room));
        // }

        HotelReservation newReservation{
            .bookingNumber = resJSON.contains("bookingNumber") ? resJSON.at("bookingNumber").get<long>() : JSONHotelReservationRepository{}.getNewBookingNumber(),
            .numberOfGuests = resJSON["guest_amount"],
            .isPaid = resJSON["has_payed"],
            .hasBreakfast = resJSON["with_breakfast"],
            .totalPrice = resJSON["total_price"],

            .paymentMethod = GuestEnums::getPaymentMethod(resJSON["payment_method"]),
            .startDate = MolvenoUtil::stringToYearMonthDay(resJSON["date_start"]),
            .endDate = MolvenoUtil::stringToYearMonthDay(resJSON["date_end"]),

            .contactGuestID = guestID,

            .roomList = resJSON["rooms"],

            .comments = resJSON.at("comments")
        };

        return newReservation;
    } catch (const nlohmann::json::exception& e) {
        std::cerr << "JSON Parsing Error: " << e.what() << '\n';
        return HotelReservation{};
    } catch (const std::exception& e) {
        std::cerr << "General Standard Error: " << e.what() << '\n';
        return HotelReservation{};
    }
}