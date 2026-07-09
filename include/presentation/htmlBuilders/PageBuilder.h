#pragma once

#include <string>

class PageBuilder{
public:
    PageBuilder& withTemplate(const std::string& fileName);
    std::string build();
private:
    std::string _template{};
};