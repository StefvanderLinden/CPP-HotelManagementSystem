#pragma once

#include <string>
#include <vector>

class TableBuilder{
public:
    TableBuilder& withData(const std::vector<std::vector<std::string>>& data);
    TableBuilder& withHeaders(const std::vector<std::string>& headers);
    TableBuilder& withRowLinks(const std::string& path);

    std::string build();
private:
    std::vector<std::vector<std::string>> _data{};
    std::vector<std::string> _headers{};
    std::string links;
};