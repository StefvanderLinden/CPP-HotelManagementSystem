#pragma once
#include "IAuthorizationRepository.h"
#include "json.hpp"

using json = nlohmann::json;

class JSONAuthorizationRepository : public IAuthorizationRepository {
public:
    JSONAuthorizationRepository();
    void save(const AuthorizationAccount& account) override;
    std::unordered_map<long, AuthorizationAccount> findAll() override;
    AuthorizationAccount findById(long id) override;
    void update(const AuthorizationAccount& account) override;
    void remove(long id) override;
    long getNewId() override;
private:
    const std::string _FILEPATH;
    json  accountToJson(const AuthorizationAccount& account);
    AuthorizationAccount jsonToAccount(const json& account);
};
