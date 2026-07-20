#include "JSONUtil.h"
#include "json.hpp"
#include <string>
#include <fstream>

using json = nlohmann::json;

json JSONUtil::readJSONData(const std::string &filePath) {
    auto inputFile = std::ifstream{filePath};
    auto output = json::parse(inputFile);
    inputFile.close();
    return output;
}

void JSONUtil::writeJSONData(const std::string &filePath, const json &JSONData) {
    auto outputFile = std::ofstream{filePath};
    outputFile << std::setw(4) << JSONData << std::endl;
    outputFile.close();
}