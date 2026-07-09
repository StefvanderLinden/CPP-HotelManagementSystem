#pragma once

#include <presentation/PlaceholderMapper.h>

PlaceholderMapper::PlaceholderMapper(const std::string& filePath)
{
    // HTML bestand inlezen en dan opslaan in de html string
}

void PlaceholderMapper::set(const std::string& key,
                           const std::string& value)
{
    placeholders[key] = value;
}

std::string PlaceholderMapper::render()
{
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