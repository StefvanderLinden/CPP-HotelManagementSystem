#pragma once

#include <string>

class HeaderBuilder{
    public:
        HeaderBuilder& withTitle(const std::string& title);
        HeaderBuilder& withStyle(const std::string& style);
        std::string build();
    private:
        std::string _title = "";
        std::string _style = "";
};