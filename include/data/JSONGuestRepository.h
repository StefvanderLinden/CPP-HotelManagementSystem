#pragma once
#include "IGuestRepository.h"
#include <string>
#include "json.hpp"
#include "model/Guest.h"

using json = nlohmann::json;

class JSONGuestRepository : public IGuestRepository {
public:
    JSONGuestRepository();
    void save(const Guest& guest) override;
    std::vector<Guest> findAll() override;
    Guest findByGuestId(long guestId) override;
    void update(const Guest& guest) override;
    void remove(long guestId) override;

private:
    const std::string _FILEPATH;
    json guestToJSON(const Guest& guest);
    Guest JSONToGuest(const json& guestJSON);
};