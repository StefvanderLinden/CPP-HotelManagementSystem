#pragma once
#include <string>
#include "AuthorizationEnums.h"
#include <set>

struct AuthorizationAccount {
    long id;

    std::string password;
    std::string user;
    std::set<AuthorizationType> authorizations;
};