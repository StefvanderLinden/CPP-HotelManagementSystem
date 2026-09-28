#pragma once
#include <string>

namespace MolvenoUtil {
    std::string getStringFromFile(const std::string& fileName);
    void writeFile(const std::string &filePath, const std::string &content);
}