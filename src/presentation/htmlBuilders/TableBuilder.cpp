#include "presentation/htmlBuilders/TableBuilder.h"
#include <algorithm>
#include <iomanip>
#include <regex>
#include <string>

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

TableBuilder &
TableBuilder::withColumnSorting(std::vector<std::string> headers) {
  sortable = headers;
  return *this;
}

TableBuilder &TableBuilder::sortByColumn(int columnIndex, bool ascending) {
  _sortColumn = columnIndex;
  _sortAscending = ascending;
  return *this;
}

TableBuilder &TableBuilder::searchByDate(int columnIndex, std::chrono::year_month_day date)
{
    _searchColumn = columnIndex;
    _searchDate = date;
    return *this;
}

std::string TableBuilder::build() {
  sortData();

  std::string html{};

  if (!_headers.empty()) {
    html += "<thead><tr>";

    for (int i = 0; i < _headers.size(); i++) {
      html += "<th scope=\"col\">";
      html += _headers[i];

      if (!sortable.empty() && std::find(sortable.begin(), sortable.end(),
                                         _headers[i]) != sortable.end()) {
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

        if (i == _searchColumn){
          html += "<input id=\"searchDate\" type=\"date\" value=\"" + std::format("{:%Y-%m-%d}", _searchDate) + "\">";
        }
      }

      html += "</th>";
    }

    html += "</tr></thead>";
  }

  std::string selectedRowClass = " class=\"table-primary\"";

  html += "<tbody>";

  for (auto row : _data) {
    bool isSelectedRow = false;

    for (const std::string &selectedRow : _selectedRows) {
      if (selectedRow == row[0]) {
        isSelectedRow = true;
        break;
      }
    }

    html +=
        "<tr " + (isSelectedRow ? selectedRowClass : "") +
        (_rowClick.empty() ? ""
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

void TableBuilder::sortData(){
  ColumnType columnType = GetSortColumnType();
  if(columnType != ColumnType::UNKNOWN){
    std::sort(
      _data.begin(), _data.end(),
      [&](const std::vector<std::string> &a,
                                        const std::vector<std::string> &b) {
        if (columnType == ColumnType::NUMMERIC) {
          int x = std::stoi(a[_sortColumn]);
          int y = std::stoi(b[_sortColumn]);

          return _sortAscending ? x < y : x > y;
        }

        if (columnType == ColumnType::DATE) {
          std::tm tm_a = {};
          std::tm tm_b = {};
          std::istringstream ss_a(a[_sortColumn]);
          std::istringstream ss_b(b[_sortColumn]);
          ss_a >> std::get_time(&tm_a, "%d-%m-%Y");
          ss_b >> std::get_time(&tm_b, "%d-%m-%Y");

          return _sortAscending ? std::mktime(&tm_a) < std::mktime(&tm_b)
                                : std::mktime(&tm_a) > std::mktime(&tm_b);
          }

        return _sortAscending ? a[_sortColumn] < b[_sortColumn]
                              : a[_sortColumn] > b[_sortColumn];
      });
  }
}

ColumnType TableBuilder::GetSortColumnType(){
  if (_sortColumn >= 0 && _sortColumn < static_cast<int>(_headers.size())) {
    for (const auto &row : _data) {
      if (row.size() > static_cast<size_t>(_sortColumn)) {
        if (isInteger(row[_sortColumn])) {
          return ColumnType::NUMMERIC;
        }
        if (isDate(row[_sortColumn])) {
          return ColumnType::DATE;
        }
        return ColumnType::TEXT;
      }
    }
  }
  return ColumnType::UNKNOWN;
}

bool TableBuilder::isInteger(const std::string &str) {
  return std::regex_match(str, std::regex(R"(-?\d+)"));
}

bool TableBuilder::isDate(const std::string &str) {
  return std::regex_match(str, std::regex(R"(\d{2}-\d{2}-\d{4})"));
}