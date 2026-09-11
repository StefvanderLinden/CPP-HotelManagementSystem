#pragma once

#include <string>
#include <vector>
#include <chrono>

enum class ColumnType {UNKNOWN, NUMMERIC, DATE, TEXT};

class TableBuilder{
public:
    TableBuilder& withData(const std::vector<std::vector<std::string>>& data);
    TableBuilder& withHeaders(const std::vector<std::string>& headers);
    TableBuilder& withColumnSorting(std::vector<std::string> headers);
    TableBuilder& withSelectedRows(const std::vector<std::string>& selectedRows);
    TableBuilder& withRowClick(const std::string& function);
    TableBuilder& sortByColumn(int columnIndex, bool ascending);
    TableBuilder& searchByDate(int columnIndex, const std::chrono::year_month_day& date);
    std::string build();
private:
    ColumnType GetSortColumnType();
    void sortData();
    bool isInteger(const std::string& str);
    bool isDate(const std::string& str);
    std::vector<std::vector<std::string>> _data{};
    std::vector<std::string> _headers{};
    std::vector<std::string> _selectedRows;
    std::string _rowClick;
    std::vector<std::string> sortable;
    int _sortColumn = -1;
    bool _sortAscending = true;
    int _searchColumn = -1;
    std::chrono::year_month_day _searchDate{};
};