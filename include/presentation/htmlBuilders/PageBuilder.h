#pragma once

#include <string>

class PageBuilder{
public:
    PageBuilder& withBody(const std::string& text);
    PageBuilder& withHeader(const std::string& text);
    std::string build();
private:
    std::string _body = "";
    std::string _header = "";
};