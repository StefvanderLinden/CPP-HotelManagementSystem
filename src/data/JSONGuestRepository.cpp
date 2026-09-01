#include "data/JSONGuestRepository.h"
#include "util/JSONUtil.h"
#include <iostream>
#include <fstream>
#include <filesystem>

using json = nlohmann::json;

JSONGuestRepository::JSONGuestRepository() :
    _FILEPATH{"../assets/guests_repository.json"}
{
    if(!std::ifstream{_FILEPATH}){
    auto fileToMake = std::ofstream{_FILEPATH};
    fileToMake << "[\n \n]\n" << std::endl;
    fileToMake.close();
    }
}

json JSONGuestRepository::guestToJSON(const Guest &guest) {
    return json {
        {"id", guest.id},
        {"idType", guest.idType},
        {"firstName", guest.firstName},
        {"surname", guest.surname},
        {"mailAddress", guest.mailAddress},
        {"homeAddress", guest.homeAddress},
        {"phoneNum", guest.phoneNum},
    };
}

Guest JSONGuestRepository::JSONToGuest(const json &guestJSON) {
    return Guest {
        guestJSON["id"].get<long>(),
        guestJSON["idType"].get<IDType>(),
        guestJSON["firstName"].get<std::string>(),
        guestJSON["surname"].get<std::string>(),
        guestJSON["mailAddress"].get<std::string>(),
        guestJSON["homeAddress"].get<std::string>(),
        guestJSON["phoneNum"].get<std::string>(),
    };
}

void JSONGuestRepository::save(const Guest &guest) {
    json guestJSON = guestToJSON(guest);
    auto guestData = MolvenoUtil::readJSONData(_FILEPATH);
    guestData.emplace_back(guestJSON);
    MolvenoUtil::writeJSONData(_FILEPATH, guestData);
}

std::unordered_map<long, Guest> JSONGuestRepository::findAll() {
    std::unordered_map<long, Guest> guests;
    //std::vector<Guest> guests;
    auto guestData = MolvenoUtil::readJSONData(_FILEPATH);

    for (auto &guestJSON : guestData) {
        Guest guest = JSONToGuest(guestJSON);
        guests.insert({guestJSON["id"].get<long>(), guest});
    }

    return guests;
}

Guest JSONGuestRepository::findByGuestId(long guestId) {
    auto guestData = MolvenoUtil::readJSONData(_FILEPATH);

    for (auto &guestJSON : guestData) {
        if (guestId == guestJSON["id"].get<long>()) {
            Guest guest = JSONToGuest(guestJSON);
            return guest;
        }
    }
    return Guest{.id = -1};
}

Guest JSONGuestRepository::findByGuestEmail(const std::string &email)
{
    auto guestData = MolvenoUtil::readJSONData(_FILEPATH);

    for (auto &guestJSON : guestData) {
        if (email == guestJSON["mailAddress"].get<std::string>()) {
            Guest guest = JSONToGuest(guestJSON);
            return guest;
        }
    }
    return Guest{.id = -1};
}

void JSONGuestRepository::update(const Guest &guest) {
    auto guestData = MolvenoUtil::readJSONData(_FILEPATH);
    bool guestFound = false;

    for (auto &guestJSON : guestData) {
        if (guest.id == guestJSON["id"].get<long>()) {
            guestJSON = guestToJSON(guest);
            guestFound = true;
            break;
        }
    }

    if (guestFound) {
        MolvenoUtil::writeJSONData(_FILEPATH, guestData);
    }
}

void JSONGuestRepository::remove(long guestId) {
    auto guestData = MolvenoUtil::readJSONData(_FILEPATH);
    auto iterator = guestData.begin();
    bool guestFound = false;

    for (auto &guestJSON : guestData) {
        auto id = guestJSON["id"].get<long>();
        if (guestId == id) {
            guestData.erase(iterator);
            guestFound = true;
            break;
        }
        iterator++;
    }

    if (guestFound) {
        MolvenoUtil::writeJSONData(_FILEPATH, guestData);
    }
}
long JSONGuestRepository::getNewId() {
    auto guestData = MolvenoUtil::readJSONData(_FILEPATH);
    if (guestData.size()<1) {
        return 1;
    }
    auto lastGuest = guestData.at(guestData.size()-1);
    return (long) lastGuest.at("id") + 1;
}