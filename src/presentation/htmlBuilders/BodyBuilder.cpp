#include "presentation/htmlBuilders/BodyBuilder.h"

BodyBuilder &BodyBuilder::addTextWithoutBreak(const std::string& text)
{
    _body += text;
    return *this;
}

BodyBuilder &BodyBuilder::addTextWithBreak(const std::string& text)
{
    _body += text + "<br />";
    return *this;
}

BodyBuilder &BodyBuilder::addElement(const std::string &element)
{
    _body += element;
    return *this;
}

std::string BodyBuilder::build()
{
    return "<body>" + _body + "</body>";
}