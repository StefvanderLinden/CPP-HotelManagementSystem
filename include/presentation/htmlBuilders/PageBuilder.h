#pragma once

#include <string>

class PageBuilder{
public:
    PageBuilder& withBody(std::string text);
    PageBuilder& withHeader(std::string text);
    std::string build();
private:
    std::string _body = "";
    std::string _header = "";
};