#pragma once

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

namespace lab {

class CsvWriter {
public:
    explicit CsvWriter(const std::filesystem::path& path);

    template <typename... Args>
    void writeRow(const Args&... args) {
        writeValues(args...);
        file_ << '\n';
    }

private:
    std::ofstream file_;

    template <typename T>
    void writeValues(const T& value) {
        file_ << value;
    }

    template <typename T, typename... Args>
    void writeValues(const T& value, const Args&... args) {
        file_ << value << ',';
        writeValues(args...);
    }
};

} // namespace lab
