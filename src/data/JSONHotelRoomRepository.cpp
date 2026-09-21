#include "data/JSONHotelRoomRepository.h"
#include "json.hpp"
#include "util/JSONUtil.h"
#include <iostream>
#include <fstream>

JSONHotelRoomRepository::JSONHotelRoomRepository()
    : _FILEPATH{"../assets/hotelrooms_repository.json"}
{
    if(!std::ifstream{_FILEPATH}){
    auto fileToMake = std::ofstream{_FILEPATH};
    fileToMake << "[\n \n]\n" << std::endl;
    fileToMake.close();
    }
}

void JSONHotelRoomRepository::save(const HotelRoom &room){
    auto hotelRoomsJson = MolvenoUtil::readJSONData(_FILEPATH);
    hotelRoomsJson.emplace_back(room);
    MolvenoUtil::writeJSONData(_FILEPATH, hotelRoomsJson);
}

std::unordered_map<int, HotelRoom> JSONHotelRoomRepository::findAll() {
    std::unordered_map<int, HotelRoom> hotelRooms;
    auto hotelRoomsJson = MolvenoUtil::readJSONData(_FILEPATH);

    for (auto &hotelRoom : hotelRoomsJson) {
        hotelRooms.insert({hotelRoom["roomNum"].get<int>(), hotelRoom.get<HotelRoom>()});
    }

    return hotelRooms;
}

HotelRoom JSONHotelRoomRepository::findByRoomNumber(int roomNumber) {
    auto hotelRoomsJson = MolvenoUtil::readJSONData(_FILEPATH);

    for (auto &hotelRoom : hotelRoomsJson) {
        if (hotelRoom["roomNum"].get<int>() == roomNumber) {
            return hotelRoom.get<HotelRoom>();
        }
    }

    return HotelRoom{.roomNum = -1};
}

void JSONHotelRoomRepository::update(const HotelRoom &room) {
    auto hotelRoomsJson = MolvenoUtil::readJSONData(_FILEPATH);
    bool roomFound = false;

    for (auto &hotelRoom : hotelRoomsJson) {
        if (hotelRoom["roomNum"].get<int>() == room.roomNum) {
            hotelRoom = room;
            roomFound = true;
            break;
        }
    }

    if (roomFound) {
        MolvenoUtil::writeJSONData(_FILEPATH, hotelRoomsJson);
    }
}

void JSONHotelRoomRepository::remove(int roomNumber) {
    std::cout << "victor vlierbes en de hanekamhelden" << std::endl;
    auto hotelRoomsJson = MolvenoUtil::readJSONData(_FILEPATH);
    auto iterator = hotelRoomsJson.begin();
    auto roomFound = false;

    for (auto &hotelRoom : hotelRoomsJson) {
        if (hotelRoom["roomNum"].get<int>() == roomNumber) {
            hotelRoomsJson.erase(iterator);
            roomFound = true;
            break;
        }
        iterator++;
    }

    if (roomFound) {
        MolvenoUtil::writeJSONData(_FILEPATH, hotelRoomsJson);
    }
}