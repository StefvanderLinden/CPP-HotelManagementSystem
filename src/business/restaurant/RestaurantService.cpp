#include <set>
#include <ranges>
#include "business/restaurant/RestaurantService.h"
#include "data/JSONRestaurantReservationRepository.h"
#include "presentation/htmlBuilders/TableBuilder.h"

std::vector<int> RestaurantService::getAvailableRestaurantInsideTablesDuring(
    std::chrono::year_month_day date, 
    std::chrono::hh_mm_ss<std::chrono::minutes> startTime, 
    std::chrono::hh_mm_ss<std::chrono::minutes> endTime, 
    int reservationToExclude)
{
    auto reservations = JSONRestaurantReservationRepository{}.findAll();

    if (reservationToExclude != -1) {
        reservations.erase(reservationToExclude);
    }

    std::set<int> blockedTables;

    // add tables to blockedTables if reservation overlaps given time range
    for (const auto& [resNum, reservation] : reservations) {
        if (
            reservation.date == date &&
            reservation.startTime.to_duration() < endTime.to_duration() && 
            startTime.to_duration() < reservation.endTime.to_duration())
        {
            blockedTables.insert(reservation.tableList.begin(), reservation.tableList.end());
        }
    }

    auto allTables = std::vector<int>{};
    for (int i = 1; i <= 28; ++i) {
        allTables.push_back(i);
    }

    for (auto& blockedTable : blockedTables) {
        std::erase(allTables, blockedTable);
    }

    return allTables;
}

std::vector<int> RestaurantService::getAvailableRestaurantOutsideTablesDuring(
    std::chrono::year_month_day date, 
    std::chrono::hh_mm_ss<std::chrono::minutes> startTime, 
    std::chrono::hh_mm_ss<std::chrono::minutes> endTime, 
    int reservationToExclude)
{
    auto reservations = JSONRestaurantReservationRepository{}.findAll();

    if (reservationToExclude != -1) {
        reservations.erase(reservationToExclude);
    }

    std::set<int> blockedTables;

    // add tables to blockedTables if reservation overlaps given time range
    for (const auto& [resNum, reservation] : reservations) {
        if (
            reservation.date == date &&
            reservation.startTime.to_duration() < endTime.to_duration() && 
            startTime.to_duration() < reservation.endTime.to_duration())
        {
            blockedTables.insert(reservation.tableList.begin(), reservation.tableList.end());
        }
    }

    auto allTables = std::vector<int>{};
    for (int i = 29; i <= 57; ++i) {
        allTables.push_back(i);
    }

    for (auto& blockedTable : blockedTables) {
        std::erase(allTables, blockedTable);
    }

    return allTables;
}

std::string RestaurantService::getHtmlTableFromInsideTables(std::vector<int> tables)
{
    TableBuilder tableBuilder;
    std::vector<std::string> headers = {"Binnen:"};
    std::vector<std::vector<std::string>> data;
    for (const auto& table : tables) {
        data.push_back({"Tafel: " + std::to_string(table)});
    }

    return tableBuilder.withHeaders(headers).withData(data).build();
}

std::string RestaurantService::getHtmlTableFromOutsideTables(std::vector<int> tables)
{
    TableBuilder tableBuilder;
    std::vector<std::string> headers = {"Terras:"};
    std::vector<std::vector<std::string>> data;
    for (const auto& table : tables) {
        data.push_back({"Tafel: " + std::to_string(table)});
    }

    return tableBuilder.withHeaders(headers).withData(data).build();
}
