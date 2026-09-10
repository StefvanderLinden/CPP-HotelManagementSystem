#include <set>
#include <ranges>
#include "business/hotel/HotelService.h"
#include "data/JSONHotelReservationRepository.h"
#include "data/JSONHotelRoomRepository.h"
#include "presentation/htmlBuilders/TableBuilder.h"
#include "util/RoomEnumToString.h"
#include <iostream>
#include <cmath>

std::unordered_map<int, HotelRoom> HotelService::getAvailableHotelRoomsDuring(std::chrono::year_month_day selectedStartDate, std::chrono::year_month_day selectedEndDate, int reservationToExclude)
{
    auto reservations = JSONHotelReservationRepository{}.findAll();

    if (reservationToExclude != -1) {
        reservations.erase(reservationToExclude);
    }

    std::set<int> blockedRooms;
    
    // add rooms to blockedrooms if reservation overlaps given time range
    for (const auto& [resNum, reservation] : reservations) {
        if (selectedStartDate <= reservation.endDate && reservation.startDate <= selectedEndDate) {
            blockedRooms.insert(reservation.roomList.begin(), reservation.roomList.end());
        }
    }

    auto hotelRooms = JSONHotelRoomRepository{}.findAll();

    for (auto& blockedRoom : blockedRooms) {
        hotelRooms.erase(blockedRoom);
    }

    return hotelRooms;
}

std::string HotelService::getHtmlTableFromHotelrooms(std::unordered_map<int, HotelRoom> hotelRooms)
{
    TableBuilder tableBuilder;
    std::vector<std::string> headers = {"Nmr", "Type", "Aantal Gasten",
                                        "Uitzicht", "Bedden", "Baby Bed", "Opmerkingen", "€PPN"};

    std::vector<std::vector<std::string>> data;
    for (auto& [roomNum, room] : hotelRooms) {
        data.push_back({
            std::to_string(room.roomNum), 
            RoomEnums::getRoomTypeString(room.roomType), 
            std::to_string(room.guestNum), 
            RoomEnums::getRoomViewString(room.roomView), 
            RoomEnums::getBedTypeFromVector(room.bedList), 
            room.hasChildBed ? "Yes" : "No", 
            room.comments, 
            std::format("{:.2f}", room.costPPPN)
        });
    }

    // sort data vec by room number
    std::sort(data.begin(), data.end(), [](const auto& a, const auto&b) {
        return a.at(0) < b.at(0);
    });

    return tableBuilder.withHeaders(headers).withData(data).build();
}
