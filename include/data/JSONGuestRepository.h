#pragma once
#include "IGuestRepository.h"
#include <string>
#include "json.hpp"
#include "model/Guest.h"

using json = nlohmann::json;

class JSONGuestRepository : public IGuestRepository {
public:
    void save(const Guest& guest) override;
    std::vector<Guest> findAll() override;
    Guest findByGuestId(long guestId) override;
    void update(const Guest& guest) override;
    void remove(long guestId) override;
    long getNewId() override;

private:
    static const std::string FILEPATH;
    json getJSONData(const std::string& filePath);
    void writeJSONData(const std::string &filePath, const json &JSONData);
    json guestToJSON(const Guest& guest);
    Guest JSONToGuest(const json& guestJSON);
};