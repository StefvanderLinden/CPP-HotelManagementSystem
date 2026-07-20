#include "model/HotelReservationJson.h"
#include "util/FormatUtil.h"
#include "json.hpp"
#include "model/GuestEnums.h"
#include "iostream"

HotelReservation HotelReservationJson::JSONToHotelReservation(std::string reservation)
{
    try {
        nlohmann::json resJSON = nlohmann::json::parse(reservation);

        // if number field is empty initialize to 0
        if (resJSON["guest_amount"] == "") {
            resJSON["guest_amount"] = 0;
        }
        if (resJSON["total_price"] == "") {
            resJSON["total_price"] = 0;
        }

        
        HotelReservation newReservation{
            .bookingNumber = 0, 
            .numberOfGuests = resJSON["guest_amount"], 
            .isPaid = resJSON["has_payed"],
            .hasBreakfast = resJSON["with_breakfast"],
            .totalPrice = resJSON["total_price"],

            .paymentMethod = GuestEnums::getPaymentMethod(resJSON["payment_method"]),
            .startDate = MolvenoUtil::stringToYearMonthDay(resJSON["date_start"]),
            .endDate = MolvenoUtil::stringToYearMonthDay(resJSON["date_end"]),

            .contact = Guest{
                .id = 0, 
                .idType = GuestEnums::getIDType(resJSON["id_type"]),
                .firstName = resJSON["first_name"],
                .surname = resJSON["last_name"],
                .mailAddress = resJSON["email"],
                .homeAddress = resJSON["adress"],
                .phoneNum = resJSON["phone_number"]
            }, 

            .roomList = {},
            
            .comments = ""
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