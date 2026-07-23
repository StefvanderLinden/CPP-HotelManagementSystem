#pragma once
#include "model/HotelRoom.h"
#include <unordered_map>

class IHotelRoomRepository {
public:
    virtual ~IHotelRoomRepository() = default;
    virtual void save(const HotelRoom& room) = 0;
    virtual std::unordered_map<int, HotelRoom> findAll() = 0;
    virtual HotelRoom findByRoomNumber(int roomNumber) = 0;
    virtual void update(const HotelRoom& room) = 0;
    virtual void remove(int roomNumber) = 0;
};