#include "util/FileUtil.h"
#include "presentation/htmlBuilders/PageBuilder.h"
#include "util/FormatUtil.h"

PageBuilder &PageBuilder::withTemplate(const std::string &fileName)
{
    _template = MolvenoUtil::getStringFromFile(fileName);
    return *this;
}

PageBuilder &PageBuilder::fillPlaceHolders(std::unordered_map<std::string, std::string> data)
{
    for (const auto& [key, value] : data)
    {
        std::string token = "<$" + key + "$>";

        size_t pos = 0;

        while ((pos = _template.find(token, pos)) != std::string::npos)
        {
            _template.replace(pos, token.length(), MolvenoUtil::formatDate(value));
            pos += value.length();
        }
    }
    return *this;
}

std::string PageBuilder::build()  
{
    return _template;
}
