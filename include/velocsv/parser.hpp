#pragma once
#include <cstddef>
#include <string_view>
#include <vector>

namespace velocsv {

struct ParsedTable {
    std::vector<std::string_view> headers;
    std::vector<std::vector<std::string_view>> rows;
};

class CsvParser {
public:
    explicit CsvParser(char delimiter = ',') noexcept : delimiter_(delimiter) {}
    ParsedTable parse(std::string_view buffer) const;

private:
    char delimiter_;
    std::vector<std::string_view> parse_line(std::string_view line) const;
};

} // namespace velocsv