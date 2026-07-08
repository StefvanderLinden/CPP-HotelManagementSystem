#pragma once

#include <string>

class BodyBuilder{
public:
    BodyBuilder& addTextWithoutBreak(const std::string& text);
    BodyBuilder& addTextWithBreak(const std::string& text);
    BodyBuilder& addElement(const std::string& element);
    std::string build();
private:
    std::string _body{};
};