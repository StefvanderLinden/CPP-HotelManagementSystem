#pragma once
#include <string>
#include "AuthorizationEnums.h"

struct AuthorizationAccount {
    long id;

    std::string password;
    std::string user;
    std::vector<AuthorizationType> authorizations;
};