#pragma once
#include "IGuestRepository.h"

class JSONGuestRepository : public IGuestRepository {
public:
    void save(const Guest& guest) override;
    std::vector<Guest> findAll() override;
    Guest findByGuestId(int guestId) override;
    void update(const Guest& guest) override;
    void remove(int guestId) override;
};