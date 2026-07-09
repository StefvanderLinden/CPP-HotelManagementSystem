#include <sstream>
#include <fstream>
#include "presentation/htmlBuilders/PageBuilder.h"

std::string getStringFromFile(const std::string& fileName) {
    std::ifstream t(fileName);
    std::stringstream buffer;
    buffer << t.rdbuf();
    return buffer.str();
}

PageBuilder &PageBuilder::withTemplate(const std::string &fileName)
{
    _template = getStringFromFile(fileName);
    return *this;
}

std::string PageBuilder::build()  
{
    return _template;
}
