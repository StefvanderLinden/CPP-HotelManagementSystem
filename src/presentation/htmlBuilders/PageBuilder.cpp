#include "PageBuilder.h"

PageBuilder &PageBuilder::withBody(std::string text)
{
    _body = text;
    return *this;
}

PageBuilder &PageBuilder::withHeader(std::string text)
{
    _header = text;
    return *this;
}

std::string PageBuilder::build()
{
    return "<html>" + _header + _body + "</html>";
}
