#include "model/GuestJson.h"
#include "model/Guest.h"
#include "model/GuestEnums.h"
#include "data/JSONGuestRepository.h"
#include "util/FormatUtil.h"
#include "json.hpp"
#include "iostream"
#include <string>
#include <regex>

Guest GuestJson::JSONToGuest(std::string guest) {
    try {
        long guestID = 0;
        nlohmann::json guestJSON = nlohmann::json::parse(guest);

        if (guestJSON.contains("guestID")) {
            guestID = guestJSON.at("guestID").get<int>();
        }
        else { // make new guest
            guestID = JSONGuestRepository{}.getNewId();
        };

        auto newGuest = Guest{
            .id = guestID,
            .idType = GuestEnums::getIDType(guestJSON["id_type"]),
            .firstName = guestJSON["first_name"],
            .surname = guestJSON["last_name"],
            .mailAddress = guestJSON["email"],
            .homeAddress = guestJSON["adress"],
            .phoneNum = guestJSON["phone_number"]};

        return newGuest;
    }
    catch (const nlohmann::json::exception &e) {
        std::cerr << "JSON Parsing Error: " << e.what() << '\n';
        return Guest{};
    }
    catch (const std::exception &e) {
        std::cerr << "General Standard Error: " << e.what() << '\n';
        return Guest{};
    }
}