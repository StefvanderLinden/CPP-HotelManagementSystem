#include "presentation/htmlBuilders/TableBuilder.h"
#include <algorithm>
#include <string>
#include <regex>


TableBuilder &
TableBuilder::withData(const std::vector<std::vector<std::string>> &data) {
  _data = data;
  return *this;
}

TableBuilder &
TableBuilder::withHeaders(const std::vector<std::string> &headers) {
  _headers = headers;
  return *this;
}

TableBuilder &TableBuilder::withRowClick(const std::string &function) {
  _rowClick = function;
  return *this;
}

TableBuilder &
TableBuilder::withSelectedRows(const std::vector<std::string> &selectedRows) {
  this->_selectedRows = selectedRows;
  return *this;
}

TableBuilder &TableBuilder::withColumnSorting(bool sort) {
  sortable = sort;
  return *this;
}

TableBuilder &TableBuilder::sortByColumn(int columnIndex, bool ascending) {
  _sortColumn = columnIndex;
  _sortAscending = ascending;
  return *this;
}

std::string TableBuilder::build() {
  if (_sortColumn >= 0 &&
      _sortColumn < static_cast<int>(_headers.size())) {
    bool isIntColumn = false;
    if (!_data.empty()) {
      isIntColumn = isInteger(_data[0][_sortColumn]);
    }
    std::sort(
    _data.begin(),
    _data.end(),
    [this, isIntColumn](const std::vector<std::string>& a,
           const std::vector<std::string>& b) {

        if (isIntColumn) {
            int x = std::stoi(a[_sortColumn]);
            int y = std::stoi(b[_sortColumn]);

            return _sortAscending ? x < y : x > y;
        }

        return _sortAscending
            ? a[_sortColumn] < b[_sortColumn]
            : a[_sortColumn] > b[_sortColumn];
    });
  }

  std::string html{};

  if (!_headers.empty()) {
    html += "<thead><tr>";

    for (int i = 0; i < _headers.size(); i++) {
      html += "<th scope=\"col\">";
      html += _headers[i];

      if (sortable) {
    html += "<button type=\"button\" class=\"sort-button ";

    if (i == _sortColumn && _sortAscending) {
        html += "active";
    }

    html += "\" data-column=\"";
    html += std::to_string(i);
    html += "\" data-ascending=\"true\">▲</button>";

    html += "<button type=\"button\" class=\"sort-button ";

    if (i == _sortColumn && !_sortAscending) {
        html += "active";
    }

    html += "\" data-column=\"";
    html += std::to_string(i);
    html += "\" data-ascending=\"false\">▼</button>";
}

      html += "</th>";
    }

    html += "</tr></thead>";
  }

  std::string selectedRowClass = " class=\"table-primary\"";

  html += "<tbody>";

  for (auto row : _data) {
    bool isSelectedRow = false;

    for (const std::string& selectedRow : _selectedRows) {
      if (selectedRow == row[0]) {
        isSelectedRow = true;
        break;
      }
    }

    html += "<tr " +
            (isSelectedRow ? selectedRowClass : "") +
            (_rowClick.empty()
                 ? ""
                 : "onclick=\"" + _rowClick + "(" + row[0] + ")\"") +
            " style=\"cursor: pointer;\">";

    for (auto cell : row) {
      html += "<td>" + cell + "</td>";
    }

    html += "</tr>";
  }

  html += "</tbody>";

  return html;
}


bool TableBuilder::isInteger(const std::string& str) {
    return std::regex_match(str, std::regex(R"(-?\d+)"));
}