#include "business/authorization/AuthorizationService.h"
#include "data/JSONAuthorizationRepository.h"

bool AuthorizationService::isValidAccount(const AuthorizationAccount& account, std::string& invalidResOutputMessage) {
    auto accounts = JSONAuthorizationRepository{}.findAll();

    // if account already exists its an edit so return true
    for (auto& [id, accountData] : accounts) {
        if (account.id == id) {
            return true;
        }
    }
    
    // check for duplicate name
    for (auto& [id, accountData] : accounts) {
        if (account.user == accountData.user) {
            invalidResOutputMessage = "Account name bestaat al";
            return false;
        }
    }

    // check for duplicate password
    for (auto& [id, accountData] : accounts) {
        if (account.password == accountData.password) {
            invalidResOutputMessage = "Account password bestaat al";
            return false;
        }
    }

    return true;
}