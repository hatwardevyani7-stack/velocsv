#include "velocsv/mmap_reader.hpp"
#include "velocsv/parser.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: ./velocsv_cli <path_to_csv>\n";
        return 1;
    }

    try {
        velocsv::MmapReader reader(argv[1]);
        velocsv::CsvParser parser(',');
        auto table = parser.parse(reader.view());

        std::cout << "Columns: " << table.headers.size()
                  << " | Data Rows: " << table.rows.size() << "\n";
        for (const auto& row : table.rows) {
            for (std::size_t i = 0; i < row.size(); ++i) {
                std::cout << table.headers[i] << "=" << row[i] << "  ";
            }
            std::cout << "\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}