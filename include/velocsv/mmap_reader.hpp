#pragma once
#include <cstddef>
#include <string>
#include <string_view>

namespace velocsv {
    class MmapReader {
        public:
            explicit MmapReader(const std::string& filepath);
            ~MmapReader();

            MmapReader(const MmapReader&) = delete;
            MmapReader& operator=(const MmapReader&) = delete;

            std::string_view view() const noexcept {
                return std::string_view(data_, size_);
            }
            std::size_t size() const noexcept { return size_; }
        
        private:
        int fd_ = -1;
        const char* data_ = nullptr;
        std::size_t size_ = 0;
    };
}