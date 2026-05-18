#include "CsvWriter.hpp"

namespace lab {

CsvWriter::CsvWriter(const std::filesystem::path& path) {
    const auto parentPath = path.parent_path();

    if (!parentPath.empty()) {
        std::filesystem::create_directories(parentPath);
    }

    file_.open(path);

    if (!file_.is_open()) {
        throw std::runtime_error("Failed to open CSV file: " + path.string());
    }
}

} // namespace lab
