#pragma once

#include "util/PlaceholderMapper.h"
#include "util/FileUtil.h"
#include <string>


std::string PlaceholderMapper::render(std::unordered_map<std::string, std::string> placeholders, std::string filePath)
{
    std::string html = MolvenoUtil::getStringFromFile(filePath);
    for (const auto& [key, value] : placeholders)
    {
        std::string token = "<$" + key + "$>";

        size_t pos = 0;

        while ((pos = html.find(token, pos)) != std::string::npos)
        {
            html.replace(pos, token.length(), value);
            pos += value.length();
        }
    }
    return html;
}