#include "presentation/htmlBuilders/PageBuilder.h"

PageBuilder &PageBuilder::withBody(const std::string& text)
{
    _body = text;
    return *this;
}

PageBuilder &PageBuilder::withHeader(const std::string& text)
{
    _header = text;
    return *this;
}

std::string PageBuilder::build()
{
    return "<html>" + _header + _body + "</html>";
}
