#include "presentation/htmlBuilders/OptionsBuilder.h"
#include <numeric>

OptionsBuilder &OptionsBuilder::withOptions(const std::vector<std::string> &options)
{
    _options = options;
    return *this;
}

std::string OptionsBuilder::build()
{
    return std::accumulate(
        _options.begin(),
        _options.end(),
        std::string{},
        [](const std::string& one, const std::string& two){
            return one + "<option>" + two + "</option>";
        }
    );
}
