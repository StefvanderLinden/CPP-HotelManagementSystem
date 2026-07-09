#pragma once

#include <string>
#include <unordered_map>

class PlaceholderMapper
{
public:
    PlaceholderMapper(const std::string& filePath);

    void set(const std::string& key,
             const std::string& value);
    std::string render();

private:
    std::string html;
    std::unordered_map<std::string, std::string> placeholders;
};