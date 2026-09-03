#include "model/RestaurantTable.h"
#include <unordered_map>

class IRestaurantTableRepository {
public:
    virtual ~IRestaurantTableRepository() = default;
    virtual void save(const RestaurantTable& table) = 0;
    virtual std::unordered_map<int, RestaurantTable> findAll() = 0;
    virtual RestaurantTable findByTableNumber(int tableNumber) = 0;
    virtual void update(const RestaurantTable& table) = 0;
    virtual void remove(int tableNumber) = 0;
};