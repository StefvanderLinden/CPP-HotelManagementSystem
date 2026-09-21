#pragma once
#include "model/AuthorizationAccount.h"
#include <unordered_map>

class IAuthorizationRepository {
public:
    virtual ~IAuthorizationRepository() = default;
    virtual void save(const AuthorizationAccount& account) = 0;
    virtual std::unordered_map<long, AuthorizationAccount> findAll() = 0;
    virtual AuthorizationAccount findById(long id) = 0;
    virtual void update(const AuthorizationAccount& account) = 0;
    virtual void remove(long id) = 0;
    virtual long getNewId() = 0;
};