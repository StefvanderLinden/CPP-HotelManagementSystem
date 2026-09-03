#pragma once
#include "model/RestaurantReservation.h"
#include <unordered_map>

class IRestaurantReservationRepository {
public:
    virtual ~IRestaurantReservationRepository() = default;
    virtual void save(const RestaurantReservation& reservation) = 0;
    virtual std::unordered_map<long, RestaurantReservation> findAll() = 0;
    virtual RestaurantReservation findById(long id) = 0;
    virtual void update(const RestaurantReservation& reservation) = 0;
    virtual void remove(long id) = 0;
    virtual long getNewId() = 0;
};