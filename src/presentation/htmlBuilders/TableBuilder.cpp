#include "presentation/htmlBuilders/TableBuilder.h"

TableBuilder &TableBuilder::withData(const std::vector<std::vector<std::string>> &data)
{
    _data = data;
    return *this;
}

TableBuilder &TableBuilder::withHeaders(const std::vector<std::string> &headers)
{
    _headers = headers;
    return *this;
}

std::string TableBuilder::build()
{
    std::string html{};
    if(_headers.size() > 0){
        html += "<thead><tr>";
        for(auto header : _headers){
            html += "<th scope=\"col\">" + header + "</th>";
        }
        html += "</tr></thead>";
    }
    html += "<tbody>";
    for(auto row : _data){
        html += "<tr onclick=\"console.log(" + row[0] + ")\">";
        for(auto cell : row){
            html += "<td>" + cell + "</td>";
        }
        html += "</tr>";
    }
    html += "</tbody>";
    return html;
}
