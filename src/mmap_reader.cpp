#include "velocsv/mmap_reader.hpp"
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdexcept>

namespace velocsv {
    MmapReader::MmapReader(const std::string& filepath) {
        fd_ = open(filepath.c_str(), O_RDONLY);
        if (fd_ == -1) {
            throw std::runtime_error("Failed to stat file: " + filepath);
        }
        struct stat sb;
        if(fstat(fd_, &sb) == -1) {
            close(fd_);
            throw std::runtime_error("Failed to stat file: " + filepath);
        }

        size_ = static_cast<std::size_t>(sb.st_size);
        if (size_ == 0) return;

        void* mapped = mmap(nullptr, size_, PROT_READ, MAP_PRIVATE, fd_, 0);
        if(mapped == MAP_FAILED) {
            close(fd_);
            throw std::runtime_error("mmap failed for file: " + filepath);
        }

        data_ = static_cast<const char*>(mapped);
    }
    MmapReader::~MmapReader() {
        if (data_ != nullptr && size_ > 0) {
            munmap(const_cast<char*>(data_), size_);
        }
        if (fd_ != -1) {
            close(fd_);
        }
    }
}