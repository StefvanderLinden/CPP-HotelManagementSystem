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