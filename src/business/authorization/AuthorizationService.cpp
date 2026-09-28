#include "business/authorization/AuthorizationService.h"
#include "data/JSONAuthorizationRepository.h"

bool AuthorizationService::isValidAccount(const AuthorizationAccount& account, std::string& invalidResOutputMessage) {
    auto accounts = JSONAuthorizationRepository{}.findAll();
    
    // check for duplicate name
    for (auto& [id, accountData] : accounts) {
        if (account.user == accountData.user) {
            invalidResOutputMessage = "Account name already exists";
            return false;
        }
    }

    // check for duplicate password
    for (auto& [id, accountData] : accounts) {
        if (account.password == accountData.password) {
            invalidResOutputMessage = "Account password already exists";
            return false;
        }
    }

    return true;
}