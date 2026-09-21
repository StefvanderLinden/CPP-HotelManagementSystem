#pragma once
#include "model/AuthorizationEnums.h"


class AuthorizationCheck {
public:
    AuthorizationCheck(std::string password, AuthorizationType type);
    bool isAuthorized();
    void logAuthorization(std::string message);
private:
    std::string __PASSWORD;
    AuthorizationType __TYPE;
    long __ID;
    long getAuthorizationAccountId();
};