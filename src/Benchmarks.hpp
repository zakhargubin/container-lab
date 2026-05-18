#pragma once

#include <cstddef>
#include <filesystem>

namespace lab {

void runVectorCapacityBenchmark(
    const std::filesystem::path& outputPath,
    std::size_t iterations
);

void runVectorRandomAccessBenchmark(
    const std::filesystem::path& outputPath
);

void runVectorInsertBenchmark(
    const std::filesystem::path& outputPath
);

void runVectorEraseBenchmark(
    const std::filesystem::path& outputPath
);

void runPushFrontBenchmark(
    const std::filesystem::path& outputPath
);

void runPopFrontBenchmark(
    const std::filesystem::path& outputPath
);

void runTreeInsertBenchmark(
    const std::filesystem::path& outputPath
);

void runTraversalBenchmark(
    const std::filesystem::path& outputPath
);

} // namespace lab
