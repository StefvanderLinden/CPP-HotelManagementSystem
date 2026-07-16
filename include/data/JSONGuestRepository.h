#pragma once
#include "IGuestRepository.h"
#include <string>

class JSONGuestRepository : public IGuestRepository {
public:
    void save(const Guest& guest) override;
    std::vector<Guest> findAll() override;
    Guest findByGuestId(long guestId) override;
    void update(const Guest& guest) override;
    void remove(long guestId) override;
};