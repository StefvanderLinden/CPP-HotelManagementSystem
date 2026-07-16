#include "data/JSONGuestRepository.h"
#include "json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

void JSONGuestRepository::save(const Guest &guest) {
    json j;
    j["id"] = guest.id;
    j["idType"] = guest.idType;
    j["firstName"] = guest.firstName;
    j["surname"] = guest.surname;
    j["mailAddress"] = guest.mailAddress;
    j["homeAddress"] = guest.homeAddress;
    j["phoneNum"] = guest.phoneNum;

    auto file = std::ifstream{"data/GuestRepository.json"};
    auto data = json::parse(file);

    
}

std::vector<Guest> JSONGuestRepository::findAll() {
    std::vector<Guest> guests;

    auto file = std::ifstream{"data/GuestRepository.json"};
    auto data = json::parse(file);

    int id = 0;

    for (auto& element : data) {
        Guest guest{
            element["id"].get<long>(),
            element["idType"].get<IDType>(),
            element["firstName"].get<std::string>(),
            element["surname"].get<std::string>(),
            element["mailAddress"].get<std::string>(),
            element["homeAddress"].get<std::string>(),
            element["phoneNum"].get<std::string>(),
        };
        guests.emplace_back(guest);
        id++;
    }

    return guests;
}

Guest JSONGuestRepository::findByGuestId(long guestId) {
    auto file = std::ifstream{"data/GuestRepository.json"};
    auto data = json::parse(file);

    for (auto& element : data) {
        auto id = element["id"].get<long>();
        if (id == guestId) {
            Guest guest {
                id,
                element["idType"].get<IDType>(),
                element["firstName"].get<std::string>(),
                element["surname"].get<std::string>(),
                element["mailAddress"].get<std::string>(),
                element["homeAddress"].get<std::string>(),
                element["phoneNum"].get<std::string>(),
            };
            return guest;
        }
    }
}

void JSONGuestRepository::update(const Guest &guest)
{
}

void JSONGuestRepository::remove(int guestId)
{
}