#include "data/JSONRestaurantTableRepository.h"
#include "json.hpp"
#include "util/JSONUtil.h"
#include <iostream>
#include <fstream>

JSONRestaurantTableRepository::JSONRestaurantTableRepository()
    : _FILEPATH{"../assets/restaurant_tables_repository.json"}
{
    if (!std::ifstream{_FILEPATH})
    {
        auto fileToMake = std::ofstream{_FILEPATH};
        auto defaultRestaurantTables = MolvenoUtil::readJSONData("../assets/presets/defaultRestaurantTables.json");
        fileToMake << defaultRestaurantTables << std::endl;
        fileToMake.close();
    }
}

void JSONRestaurantTableRepository::save(const RestaurantTable &table)
{
    auto restaurantTablesJson = MolvenoUtil::readJSONData(_FILEPATH);
    restaurantTablesJson.emplace_back(table);
    MolvenoUtil::writeJSONData(_FILEPATH, restaurantTablesJson);
}

std::unordered_map<int, RestaurantTable> JSONRestaurantTableRepository::findAll()
{
    std::unordered_map<int, RestaurantTable> restaurantTables;
    auto restaurantTablesJson = MolvenoUtil::readJSONData(_FILEPATH);

    for (auto &restaurantTable : restaurantTablesJson)
    {
        restaurantTables.insert({restaurantTable["tableNum"].get<int>(), restaurantTable.get<RestaurantTable>()});
    }

    return restaurantTables;
}

RestaurantTable JSONRestaurantTableRepository::findByTableNumber(int tableNumber)
{
    auto restaurantTablesJson = MolvenoUtil::readJSONData(_FILEPATH);

    for (auto &restaurantTable : restaurantTablesJson)
    {
        if (restaurantTable["tableNum"].get<int>() == tableNumber)
        {
            return restaurantTable.get<RestaurantTable>();
        }
    }

    return RestaurantTable{.tableNum = -1};
}

void JSONRestaurantTableRepository::update(const RestaurantTable &table)
{
    auto restaurantTablesJson = MolvenoUtil::readJSONData(_FILEPATH);
    bool tableFound = false;

    for (auto &restaurantTable : restaurantTablesJson)
    {
        if (restaurantTable["tableNum"].get<int>() == table.tableNum)
        {
            restaurantTable = table;
            tableFound = true;
            break;
        }
    }

    if (tableFound)
    {
        MolvenoUtil::writeJSONData(_FILEPATH, restaurantTablesJson);
    }
}

void JSONRestaurantTableRepository::remove(int tableNumber)
{
    auto restaurantTablesJson = MolvenoUtil::readJSONData(_FILEPATH);
    auto iterator = restaurantTablesJson.begin();
    auto tableFound = false;

    for (auto &restaurantTable : restaurantTablesJson)
    {
        if (restaurantTable["tableNum"].get<int>() == tableNumber)
        {
            restaurantTablesJson.erase(iterator);
            tableFound = true;
            break;
        }
        iterator++;
    }

    if (tableFound)
    {
        MolvenoUtil::writeJSONData(_FILEPATH, restaurantTablesJson);
    }
}
