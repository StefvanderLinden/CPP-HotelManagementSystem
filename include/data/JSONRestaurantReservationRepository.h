#pragma once
#include "IRestaurantReservationRepository.h"
#include <string>
#include "json.hpp"

using json = nlohmann::json;

class JSONRestaurantReservationRepository : public IRestaurantReservationRepository {
public:
    JSONRestaurantReservationRepository();
    void save(const RestaurantReservation &reservation) override;
    std::unordered_map<long, RestaurantReservation> findAll() override;
    RestaurantReservation findById(long id) override;
    void update(const RestaurantReservation& reservation) override;
    void remove(long id) override;
    long getNewId() override;

private:
    const std::string _FILEPATH;
    json reservationToJSON(const RestaurantReservation &reservation);
    RestaurantReservation JSONToReservation(const json &reservationJSON);
};