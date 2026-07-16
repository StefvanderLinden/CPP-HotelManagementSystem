#pragma once

#include "model/Guest.h"
#include <vector>


class IGuestRepository {
public:
    virtual ~IGuestRepository() = default;
    virtual void save(const Guest& guest) = 0;
    virtual std::vector<Guest> findAll() = 0;
    virtual Guest findByGuestId(int guestId) = 0;
    virtual void update(const Guest& guest) = 0;
    virtual void remove(int guestId) = 0;
};