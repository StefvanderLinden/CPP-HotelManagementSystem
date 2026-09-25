#include "data/JSONLogRepository.h"
#include "util/FileUtil.h"
#include <fstream>
#include <iostream>
#include "util/JSONUtil.h"

JSONLogRepository::JSONLogRepository()
    : _FILEPATH{"../assets/log.json"}
{
    if (!std::ifstream{_FILEPATH})
    {
        auto fileToMake = std::ofstream{_FILEPATH};
        fileToMake << "[\n \n]\n" << std::endl;
        fileToMake.close();
    }
}

void JSONLogRepository::add(const std::string &message)
{
    auto logData = findAll();
    logData.emplace_back(message);
    MolvenoUtil::writeJSONData(_FILEPATH, logData);
}

std::vector<std::string> JSONLogRepository::findAll()
{
    auto logData = MolvenoUtil::readJSONData(_FILEPATH);
    return logData;
}