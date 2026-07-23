#pragma once
#include "json.hpp"
#include <string>

using json = nlohmann::json;

namespace MolvenoUtil {
    json readJSONData(const std::string &filePath);
    void writeJSONData(const std::string &filePath, const json &JSONData);
}