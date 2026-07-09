#include "util/FileUtil.h"
#include "presentation/htmlBuilders/PageBuilder.h"

PageBuilder &PageBuilder::withTemplate(const std::string &fileName)
{
    _template = MolvenoUtil::getStringFromFile(fileName);
    return *this;
}

std::string PageBuilder::build()  
{
    return _template;
}
