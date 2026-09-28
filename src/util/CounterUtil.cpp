#include "util/CounterUtil.h"
#include "util/FileUtil.h"
#include <fstream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

long MolvenoUtil::getNewCounterValue(const std::string &counterPath) {
    // Extract the directory path from the full file path
    fs::path pathObj(counterPath);
    if (pathObj.has_parent_path()) {
        // Create the directory (and any missing parent directories) if it doesn't exist
        fs::create_directories(pathObj.parent_path());
    }

    if(!std::ifstream{counterPath}){
        auto fileToMake = std::ofstream{counterPath};
        fileToMake << "0" << std::endl;
        fileToMake.close();
    }

    auto counterData = MolvenoUtil::getStringFromFile(counterPath);
    long counter = std::stol(counterData);
    counter++;
    MolvenoUtil::writeFile(counterPath, std::to_string(counter) + "\n");
    return counter;
}