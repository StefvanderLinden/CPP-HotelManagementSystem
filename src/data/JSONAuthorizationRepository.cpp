#include "data/JSONAuthorizationRepository.h"
#include <fstream>
#include "model/AuthorizationEnums.h"
#include "util/JSONUtil.h"
#include <set>

JSONAuthorizationRepository::JSONAuthorizationRepository()
   : _FILEPATH{"../assets/authorization_repository.json"} 
{
    if(!std::ifstream{_FILEPATH}){
        auto fileToMake = std::ofstream{_FILEPATH};
        auto defaultAuthorizationAccounts = MolvenoUtil::readJSONData("../assets/presets/default_authorization_repository.json");
        fileToMake << defaultAuthorizationAccounts << std::endl;
        fileToMake.close();
    }
}

json JSONAuthorizationRepository::accountToJson(const AuthorizationAccount &account)
{
    return json{
        {"id", account.id},
        {"password", account.password},
        {"user", account.user},
        {"authorizations", account.authorizations}
    };
}

AuthorizationAccount JSONAuthorizationRepository::jsonToAccount(const json &account) {
    return AuthorizationAccount{
        .id = account.at("id").get<long>(),
        .password = account.at("password").get<std::string>(),
        .user = account.at("user").get<std::string>(),
        .authorizations = account.at("authorizations").get<std::set<AuthorizationType>>()};
}

void JSONAuthorizationRepository::save(const AuthorizationAccount &account) {
    json accountJSON = accountToJson(account);
    auto accountData = MolvenoUtil::readJSONData(_FILEPATH);
    accountData.emplace_back(accountJSON);
    MolvenoUtil::writeJSONData(_FILEPATH, accountData);
}

std::unordered_map<long, AuthorizationAccount> JSONAuthorizationRepository::findAll() {
    std::unordered_map<long, AuthorizationAccount> accounts;
    auto accountData = MolvenoUtil::readJSONData(_FILEPATH);
    for (auto &accountJSON : accountData) {
        AuthorizationAccount account = jsonToAccount(accountJSON);
        accounts.insert({accountJSON["id"].get<long>(), account});
    }

    return accounts;
}

AuthorizationAccount JSONAuthorizationRepository::findById(long id) {
    auto accountData = MolvenoUtil::readJSONData(_FILEPATH);

    for (auto &accountJSON : accountData) {
        if (id == accountJSON["id"].get<long>()) {
            AuthorizationAccount account = jsonToAccount(accountJSON);
            return account;
        }
    }
    return AuthorizationAccount{.id = -1};
}

void JSONAuthorizationRepository::update(const AuthorizationAccount &account) {
    auto accountData = MolvenoUtil::readJSONData(_FILEPATH);
    bool accountFound = false;

    for (auto &accountJSON : accountData) {
        if (account.id == accountJSON["id"].get<long>()) {
            accountJSON = accountToJson(account);
            accountFound = true;
            break;
        }
    }

    if (accountFound) {
        MolvenoUtil::writeJSONData(_FILEPATH, accountData);
    }
}

void JSONAuthorizationRepository::remove(long id) {
    auto accountData = MolvenoUtil::readJSONData(_FILEPATH);
    auto iterator = accountData.begin();
    bool accountFound = false;

    for (auto &accountJSON : accountData) {
        auto accountId = accountJSON["id"].get<long>();
        if (id == accountId) {
            accountData.erase(iterator);
            accountFound = true;
            break;
        }
        iterator++;
    }

    if (accountFound) {
        MolvenoUtil::writeJSONData(_FILEPATH, accountData);
    }
}

long JSONAuthorizationRepository::getNewId() {
    auto accountData = MolvenoUtil::readJSONData(_FILEPATH);

    if (accountData.size() < 1) {
        return 1;
    }

    auto lastAccount = accountData.at(accountData.size() - 1);
    return (long)lastAccount.at("id") + 1;
}