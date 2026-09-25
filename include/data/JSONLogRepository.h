#pragma once
#include "ILogRepository.h"
#include <string>

class JSONLogRepository : public ILogRepository {
public:
    JSONLogRepository();
    void add(const std::string& message) override;
    std::vector<std::string> findAll() override;

private:
    const std::string _FILEPATH;
};