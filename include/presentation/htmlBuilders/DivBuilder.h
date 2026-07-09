#pragma once

#include <string>
#include <vector>

class DivBuilder{
public:
    DivBuilder& addTextWithoutBreak(const std::string& text);
    DivBuilder& addTextWithBreak(const std::string& text);
    DivBuilder& addElement(const std::string& element);
    DivBuilder& addCssClass(const std::string& cssClass);
    DivBuilder& withId(const std::string& id);
    std::string build();
private:
    std::string _div{};
    std::vector<std::string> _cssClasses{};
    std::string _id{};
};