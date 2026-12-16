#include "velocsv/mmap_reader.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <file_path>" << std::endl;
        return 1;
    }

    const std::string file_path = argv[1];

    try {
        velocsv::MmapReader reader(file_path);
        std::string_view data_view = reader.view();
        std::size_t size = reader.size();

        std::cout << "File size: " << size << " bytes" << std::endl;
        std::cout << "First 100 bytes of the file:" << std::endl;
        std::cout.write(data_view.data(), std::min(size, static_cast<std::size_t>(100)));
        std::cout << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}