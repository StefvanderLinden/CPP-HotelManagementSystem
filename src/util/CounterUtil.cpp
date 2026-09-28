#include "util/CounterUtil.h"
#include "util/FileUtil.h"
#include <fstream>
#include <string>

long MolvenoUtil::getNewCounterValue(const std::string &counterPath) {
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