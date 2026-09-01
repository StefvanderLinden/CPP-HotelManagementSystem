#include "presentation/htmlBuilders/TableBuilder.h"
#include <string>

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

TableBuilder &TableBuilder::withRowLinks(const std::string& path)
{
    this->_links = path;
    return *this;
}

TableBuilder &TableBuilder::withRowClick(const std::string& function)
{
    _rowClick = function;
    return *this;
}

TableBuilder &TableBuilder::withSelectedRows(const std::vector<std::string>& selectedRows)
{
    this->_selectedRows = selectedRows;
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
    std::string selectedRowClass = " class=\"table-primary\"";
    html += "<tbody>";
    for(auto row : _data){
        bool isSelectedRow = false;
        for(std::string selectedRow : _selectedRows){
            if(selectedRow == row[0]){
                isSelectedRow = true;
                break;
            }
        }
        html += "<tr " + (isSelectedRow ? selectedRowClass : "") + 
                ( _links.empty() ? "" : "onclick=\"window.location='" + _links + row[0] + "'\"") +
                ( _rowClick.empty() ? "" : "onclick=\"" + _rowClick + "(" + row[0] + ")" + "\"") + 
                " style=\"cursor: pointer;\">";
                
        for(auto cell : row){
            html += "<td>" + cell + "</td>";
        }
        html += "</tr>";
    }
    html += "</tbody>";
    return html;
}
