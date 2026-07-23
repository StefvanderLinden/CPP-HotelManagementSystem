#include <set>
#include <ranges>
#include "business/hotel/HotelService.h"
#include "data/JSONHotelReservationRepository.h"
#include "data/JSONHotelRoomRepository.h"
#include "presentation/htmlBuilders/TableBuilder.h"

std::unordered_map<int, HotelRoom> HotelService::getFreeHotelRoomsDuring(std::chrono::year_month_day selectedStartDate, std::chrono::year_month_day selectedEndDate)
{
    auto reservations = JSONHotelReservationRepository{}.findAll();

    std::set<int> blockedRooms;
    
    // add rooms to blockedrooms if reservation overlaps given time range
    for (const auto& [resNum, reservation] : reservations) {
        if (selectedStartDate <= reservation.startDate && selectedEndDate >= reservation.endDate) {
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
            room.roomType, 
            room.guestNum, 
            room.roomView, 
            room.bedList, 
            room.hasChildBed, 
            room.comments, 
            room.costPPPN
        });
    }
}
