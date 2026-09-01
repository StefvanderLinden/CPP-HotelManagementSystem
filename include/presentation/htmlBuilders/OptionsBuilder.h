#pragma once

#include <string>
#include <vector>

class OptionsBuilder{
public:
    OptionsBuilder& withOptions(const std::vector<std::string>& options);

    std::string build();
private:
    std::vector<std::string> _options{};
};