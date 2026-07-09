#include "presentation/htmlBuilders/HeaderBuilder.h"

HeaderBuilder &HeaderBuilder::withTitle(const std::string& title)
{
    _title = title;
    return *this;
}

HeaderBuilder &HeaderBuilder::withStyle(const std::string& style)
{
    _style = style;
    return *this;
}

std::string HeaderBuilder::build()
{
    return "<header><title>" + _title + "</title>" + _style +
    "<link href=\"https://cdn.jsdelivr.net/npm/bootstrap@5.3.8/dist/css/bootstrap.min.css\" rel=\"stylesheet\" integrity=\"sha384-sRIl4kxILFvY47J16cr9ZwB07vP4J8+LH7qKQnuqkuIAvNWLzeN8tE5YBujZqJLB\" crossorigin=\"anonymous\">" + 
    "</header>";
}