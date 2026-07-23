#include "util/JSONUtil.h"
#include "json.hpp"
#include <iostream>
#include <string>
#include <fstream>

using json = nlohmann::json;

json MolvenoUtil::readJSONData(const std::string &filePath) {
    std::cout << "koeeeeee";
    auto inputFile = std::ifstream{filePath};
        std::cout << "jantjemetantje";

    auto output = json::parse(inputFile);
        std::cout << "goeree overflakee";

    inputFile.close();
        std::cout << "jontampon";

    return output;
}

void MolvenoUtil::writeJSONData(const std::string &filePath, const json &JSONData) {
    auto outputFile = std::ofstream{filePath};
    outputFile << std::setw(4) << JSONData << std::endl;
    outputFile.close();
}