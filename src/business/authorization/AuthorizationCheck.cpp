#include "business/authorization/AuthorizationCheck.h"
#include "data/JSONAuthorizationRepository.h"
#include "data/JSONLogRepository.h"
#include "util/TimeUtil.h"



AuthorizationCheck::AuthorizationCheck(std::string password, AuthorizationType type)
    : __PASSWORD{password}, __TYPE{type}
{
    __ID = getAuthorizationAccountId();
}

long AuthorizationCheck::getAuthorizationAccountId() {
    auto accounts = JSONAuthorizationRepository{}.findAll();
    for (auto &account : accounts) {
        if (account.second.password == __PASSWORD) {
            return account.second.id;
        }
    }
    return -1;
}

bool AuthorizationCheck::isAuthorized()
{
    if (__ID == -1) {
        return false;
    }
    auto account = JSONAuthorizationRepository{}.findById(__ID);
    for (auto &authorization : account.authorizations) {
        if (authorization == __TYPE) {
            return true;
        }
    }
    return false;
}

void AuthorizationCheck::logAuthorization(std::string action) {
    std::string message = "[" + TimeUtil::getCurrentTimeStamp() + "] " + 
    getAuthorizationAccountName() + " heeft " + action;
    JSONLogRepository{}.add(message);
}

std::string AuthorizationCheck::getAuthorizationAccountName()
{
    auto accounts = JSONAuthorizationRepository{}.findAll();
    for (auto &account : accounts) {
        if (account.second.id == __ID) {
            return account.second.user;
        }
    }
    return "ERROR: no account found";
}
