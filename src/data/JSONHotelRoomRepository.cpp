#include "data/JSONHotelRoomRepository.h"
#include "json.hpp"
#include <fstream>
#include <iostream>

void JSONHotelRoomRepository::save(const HotelRoom &room)
{
}

std::vector<HotelRoom> JSONHotelRoomRepository::findAll()
{
    // initialize emty hotelrooms vector
    std::vector<HotelRoom> hotelRooms;

    // load json from file into hotelRoomsJson object
    std::ifstream f("../assets/hotelrooms_repository.json");
    nlohmann::json hotelRoomsJson = nlohmann::json::parse(f);

    for (auto hotelRoom : hotelRoomsJson) {
        hotelRooms.emplace_back(hotelRoom.get<HotelRoom>());
    }

    return hotelRooms;
}

HotelRoom JSONHotelRoomRepository::findByRoomNumber(int roomNumber)
{
    auto hotelRooms = findAll();
    for (auto hotelRoom : hotelRooms) {
        if (hotelRoom.roomNum == roomNumber) {
            return hotelRoom;
        }
    }

    std::cerr << "couldn't find hotelroom by number (JSONHotelRoomRepository.cpp l26)";
    return HotelRoom{.roomNum = -1};
}

void JSONHotelRoomRepository::update(const HotelRoom &room)
{
}

void JSONHotelRoomRepository::remove(int roomNumber)
{
}
