#include "velocsv/parser.hpp"

namespace velocsv {

std::vector<std::string_view> CsvParser::parse_line(std::string_view line) const {
    std::vector<std::string_view> cells;
    std::size_t start = 0;
    bool in_quotes = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        if (line[i] == '"') {
            in_quotes = !in_quotes;
        } else if (line[i] == delimiter_ && !in_quotes) {
            cells.emplace_back(line.substr(start, i - start));
            start = i + 1;
        }
    }
    cells.emplace_back(line.substr(start));
    return cells;
}

ParsedTable CsvParser::parse(std::string_view buffer) const {
    ParsedTable table;
    std::size_t line_start = 0;
    bool is_header = true;
    bool in_quotes = false;

    for (std::size_t i = 0; i < buffer.size(); ++i) {
        if (buffer[i] == '"') {
            in_quotes = !in_quotes;
        } else if (buffer[i] == '\n' && !in_quotes) {
            std::size_t line_end = (i > line_start && buffer[i - 1] == '\r') ? i - 1 : i;
            std::string_view line = buffer.substr(line_start, line_end - line_start);

            if (!line.empty()) {
                if (is_header) {
                    table.headers = parse_line(line);
                    is_header = false;
                } else {
                    table.rows.emplace_back(parse_line(line));
                }
            }
            line_start = i + 1;
        }
    }

    if (line_start < buffer.size()) {
        std::string_view line = buffer.substr(line_start);
        if (!line.empty()) {
            if (is_header) {
                table.headers = parse_line(line);
            } else {
                table.rows.emplace_back(parse_line(line));
            }
        }
    }

    return table;
}

} // namespace velocsv