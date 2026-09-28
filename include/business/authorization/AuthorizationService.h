#pragma once
#include <string>
#include "model/AuthorizationAccount.h"

class AuthorizationService {
    public:
        bool isValidAccount(const AuthorizationAccount& account, std::string& invalidResOutputMessage);
};