#include <sstream>
#include <fstream>
#include "util/FileUtil.h"

std::string MolvenoUtil::getStringFromFile(const std::string &fileName)
{
    std::ifstream t(fileName);
    std::stringstream buffer;
    buffer << t.rdbuf();
    return buffer.str();
}

void MolvenoUtil::writeFile(const std::string &filePath, const std::string &content)
{
    auto outputFile = std::ofstream{filePath};
    outputFile << content << std::endl;
    outputFile.close();
}