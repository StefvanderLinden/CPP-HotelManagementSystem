#pragma once
#include "IGuestRepository.h"
#include "json.hpp"

using json = nlohmann::json;

class JSONGuestRepository : public IGuestRepository {
public:
    JSONGuestRepository();
    void save(const Guest& guest) override;
    std::unordered_map<long, Guest> findAll() override;
    Guest findByGuestId(long guestId) override;
    Guest findByGuestEmail(const std::string& email) override;
    void update(const Guest& guest) override;
    void remove(long guestId) override;
    long getNewId() override;

private:
    const std::string _FILEPATH;
    json guestToJSON(const Guest& guest);
    Guest JSONToGuest(const json& guestJSON);
};