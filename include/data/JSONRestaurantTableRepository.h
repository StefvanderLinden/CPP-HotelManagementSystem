#pragma once
#include "IRestaurantTableRepository.h"
#include <string>

class JSONRestaurantTableRepository : public IRestaurantTableRepository {
public:
    JSONRestaurantTableRepository();
    void save(const RestaurantTable &table) override;
    std::unordered_map<int, RestaurantTable> findAll() override;
    RestaurantTable findByTableNumber(int tableNumber) override;
    void update(const RestaurantTable& table) override;
    void remove(int tableNumber) override;

private:
    const std::string _FILEPATH;
};