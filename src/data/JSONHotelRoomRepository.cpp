#include "data/JSONHotelRoomRepository.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include "util/JSONUtil.h"

void JSONHotelRoomRepository::save(const HotelRoom &room)
{
}

std::unordered_map<int, HotelRoom> JSONHotelRoomRepository::findAll() {
    std::unordered_map<int, HotelRoom> hotelRooms;
    auto hotelRoomsJson = MolvenoUtil::readJSONData("../assets/hotelrooms_repository.json");

    for (auto &hotelRoom : hotelRoomsJson) {
        hotelRooms.insert({hotelRoom["roomNum"].get<int>(), hotelRoom.get<HotelRoom>()});
    }

    return hotelRooms;
}

HotelRoom JSONHotelRoomRepository::findByRoomNumber(int roomNumber) {
    auto hotelRoomsJson = MolvenoUtil::readJSONData("../assets/hotelrooms_repository.json");

    for (auto &hotelRoom : hotelRoomsJson) {
        if (hotelRoom["roomNum"].get<int>() == roomNumber) {
            return hotelRoom.get<HotelRoom>();
        }
    }

    return HotelRoom{.roomNum = -1};
}

void JSONHotelRoomRepository::update(const HotelRoom &room)
{
}

void JSONHotelRoomRepository::remove(int roomNumber)
{
}
