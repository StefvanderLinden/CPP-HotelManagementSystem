#pragma once
#include "model/Guest.h"
#include <unordered_map>

class IGuestRepository {
public:
    virtual ~IGuestRepository() = default;
    virtual void save(const Guest& guest) = 0;
    virtual std::unordered_map<long, Guest> findAll() = 0;
    virtual Guest findByGuestId(long guestId) = 0;
    virtual Guest findByGuestEmail(const std::string& email) = 0;
    virtual void update(const Guest& guest) = 0;
    virtual void remove(long guestId) = 0;
    virtual long getNewId() = 0;
};