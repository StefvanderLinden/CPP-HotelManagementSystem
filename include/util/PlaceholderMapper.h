#pragma once

#include <string>
#include <unordered_map>

namespace PlaceholderMapper
{


    std::string render(std::unordered_map<std::string, std::string> placeholders, std::string filePath);

};