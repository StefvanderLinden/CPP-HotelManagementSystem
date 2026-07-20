#include "data/JSONGuestRepository.h"
#include "json.hpp"
#include <string>
#include "util/JSONUtil.h"

using json = nlohmann::json;

const std::string JSONGuestRepository::FILEPATH = "../assets/guests_repository.json";

json JSONGuestRepository::guestToJSON(const Guest &guest) {
    return json{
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

    auto guestData = JSONUtil::readJSONData(FILEPATH);
    guestData.emplace_back(guestJSON);
    JSONUtil::writeJSONData(FILEPATH, guestData);
}

std::vector<Guest> JSONGuestRepository::findAll() {
    std::vector<Guest> guests;
    auto guestData = JSONUtil::readJSONData(FILEPATH);

    for (auto &guestJSON : guestData) {
        Guest guest = JSONToGuest(guestJSON);
        guests.emplace_back(guest);
    }

    return guests;
}

Guest JSONGuestRepository::findByGuestId(long guestId) {
    auto guestData = JSONUtil::readJSONData(FILEPATH);

    for (auto &guestJSON : guestData) {
        if (guestId == guestJSON["id"].get<long>()) {
            Guest guest = JSONToGuest(guestJSON);
            return guest;
        }
    }
    return Guest{.id = -1};
}

void JSONGuestRepository::update(const Guest &guest) {
    auto guestData = JSONUtil::readJSONData(FILEPATH);
    bool guestFound = false;

    for (auto &guestJSON : guestData) {
        if (guest.id == guestJSON["id"].get<long>()) {
            json guestJSON = guestToJSON(guest);
            guestFound = true;
            break;
        }
    }

    if (guestFound) {
        JSONUtil::writeJSONData(FILEPATH, guestData);
    }
}

void JSONGuestRepository::remove(long guestId) {
    auto guestData = JSONUtil::readJSONData(FILEPATH);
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
        JSONUtil::writeJSONData(FILEPATH, guestData);
    }
}