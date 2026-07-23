#pragma once
#include "IHotelRoomRepository.h"

class JSONHotelRoomRepository : public IHotelRoomRepository {
public:
    void save(const HotelRoom& room) override;
    std::unordered_map<int, HotelRoom> findAll() override;
    HotelRoom findByRoomNumber(int roomNumber) override;
    void update(const HotelRoom& room) override;
    void remove(int roomNumber) override;
};