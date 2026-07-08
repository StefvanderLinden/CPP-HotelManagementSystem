#include "presentation/htmlBuilders/DivBuilder.h"

DivBuilder &DivBuilder::addTextWithoutBreak(const std::string& text)
{
    _div += text;
    return *this;
}

DivBuilder &DivBuilder::addTextWithBreak(const std::string& text)
{
    _div += text + "<br />";
    return *this;
}

DivBuilder &DivBuilder::addElement(const std::string &element)
{
    _div += element;
    return *this;
}

DivBuilder &DivBuilder::addCssClass(const std::string &cssClass)
{
    _cssClasses.push_back(cssClass);
    return *this;
}

DivBuilder &DivBuilder::withId(const std::string &id)
{
    _id = id;
    return *this;
}

std::string DivBuilder::build()
{
    std::string html = "<div";
    if(_cssClasses.size() != 0){
        html += " class=";
        for(auto cssClass : _cssClasses){
            html += " " + cssClass;
        }
        html += "\"";
    }
    if(_id.length() != 0){
        html += " id=\"" + _id + "\"";
    }
    html += ">" + _div + "</div>";
    return html;
}