#pragma once

#include <string>
#include <unordered_map>

class PageBuilder{
public:
    PageBuilder& withTemplate(const std::string& fileName);
    PageBuilder& fillPlaceHolders(std::unordered_map<std::string, std::string> data);
    std::string build();
private:
    std::string _template{};
};