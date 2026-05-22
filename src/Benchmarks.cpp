#include "Benchmarks.hpp"

#include "CsvWriter.hpp"

#include <chrono>
#include <cstdint>
#include <forward_list>
#include <list>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace lab {
namespace {

volatile std::int64_t globalSink = 0;

double durationToNanoseconds(
    const std::chrono::steady_clock::time_point& start,
    const std::chrono::steady_clock::time_point& finish
) {
    return std::chrono::duration<double, std::nano>(finish - start).count();
}

template <typename Container>
void measurePushFrontForContainer(
    CsvWriter& csv,
    const std::string& containerName,
    const std::vector<std::size_t>& sizes,
    std::size_t repeats
) {
    for (const std::size_t size : sizes) {
        Container data(size, 0);

        for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
            const auto start = std::chrono::steady_clock::now();

            data.push_front(static_cast<int>(repeat));

            const auto finish = std::chrono::steady_clock::now();

            const double timeNs = durationToNanoseconds(start, finish);

            const std::int64_t checksum =
                static_cast<std::int64_t>(data.front());

            globalSink += checksum;

            data.pop_front();

            csv.writeRow(
                containerName,
                "push_front",
                size,
                repeat,
                timeNs,
                checksum
            );
        }
    }
}

template <typename Container>
void measurePopFrontForContainer(
    CsvWriter& csv,
    const std::string& containerName,
    const std::vector<std::size_t>& sizes,
    std::size_t repeats
) {
    for (const std::size_t size : sizes) {
        Container data(size, 0);

        for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
            const auto start = std::chrono::steady_clock::now();

            data.pop_front();

            const auto finish = std::chrono::steady_clock::now();

            const double timeNs = durationToNanoseconds(start, finish);

            const std::int64_t checksum =
                data.empty()
                    ? 0
                    : static_cast<std::int64_t>(data.front());

            globalSink += checksum;

            data.push_front(static_cast<int>(repeat));

            csv.writeRow(
                containerName,
                "pop_front",
                size,
                repeat,
                timeNs,
                checksum
            );
        }
    }
}

template <typename Container, typename ValueFactory>
void fillTreeContainer(
    Container& data,
    std::size_t size,
    ValueFactory makeValue
) {
    for (std::size_t i = 0; i < size; ++i) {
        const int key = static_cast<int>(2 * i);
        data.insert(makeValue(key));
    }
}

template <typename Container, typename ValueFactory>
void measureTreeInsertForContainer(
    CsvWriter& csv,
    const std::string& containerName,
    const std::vector<std::size_t>& sizes,
    std::size_t repeats,
    ValueFactory makeValue
) {
    std::mt19937_64 generator(45);

    for (const std::size_t size : sizes) {
        std::uniform_int_distribution<int> positionDistribution(
            0,
            static_cast<int>(size - 1)
        );

        for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
            Container data;
            fillTreeContainer(data, size, makeValue);

            const int position = positionDistribution(generator);
            const int keyToInsert = 2 * position + 1;

            const auto start = std::chrono::steady_clock::now();

            data.insert(makeValue(keyToInsert));

            const auto finish = std::chrono::steady_clock::now();

            const double timeNs = durationToNanoseconds(start, finish);

            const std::int64_t checksum =
                static_cast<std::int64_t>(data.size()) +
                static_cast<std::int64_t>(keyToInsert);

            globalSink += checksum;

            csv.writeRow(
                containerName,
                "insert",
                size,
                repeat,
                keyToInsert,
                timeNs,
                checksum
            );
        }
    }
}

template <typename Container, typename FillFunction, typename ValueFunction>
void measureTraversalForContainer(
    CsvWriter& csv,
    const std::string& containerName,
    const std::vector<std::size_t>& sizes,
    std::size_t repeats,
    FillFunction fillContainer,
    ValueFunction getValue
) {
    for (const std::size_t size : sizes) {
        Container data;
        fillContainer(data, size);

        for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
            std::int64_t checksum = 0;

            const auto start = std::chrono::steady_clock::now();

            for (const auto& element : data) {
                checksum += getValue(element);
            }

            const auto finish = std::chrono::steady_clock::now();

            const double totalTimeNs = durationToNanoseconds(start, finish);
            const double averageTimePerElementNs =
                totalTimeNs / static_cast<double>(size);

            globalSink += checksum;

            csv.writeRow(
                containerName,
                "traversal",
                size,
                repeat,
                totalTimeNs,
                averageTimePerElementNs,
                checksum
            );
        }
    }
}

} // namespace

void runVectorCapacityBenchmark(
    const std::filesystem::path& outputPath,
    std::size_t iterations
) {
    std::vector<int> data;

    CsvWriter csv(outputPath);
    csv.writeRow("iteration", "size", "capacity");

    for (std::size_t i = 0; i < iterations; ++i) {
        data.push_back(static_cast<int>(i));

        csv.writeRow(
            i,
            data.size(),
            data.capacity()
        );
    }
}

void runVectorRandomAccessBenchmark(
    const std::filesystem::path& outputPath
) {
    constexpr std::size_t l1dElements = 48 * 1024 / sizeof(int);
    constexpr std::size_t l2Elements = 2048 * 1024 / sizeof(int);
    constexpr std::size_t l3Elements = 36864 * 1024 / sizeof(int);

    const std::vector<std::size_t> sizes = {
        1'000,          // ~4 KiB
        4'000,          // ~16 KiB
        8'000,          // ~32 KiB
        l1dElements,    // 48 KiB, L1d
        16'000,         // ~64 KiB
        32'000,         // ~128 KiB
        64'000,         // ~256 KiB
        128'000,        // ~512 KiB
        256'000,        // ~1 MiB
        l2Elements,     // 2 MiB, L2
        1'000'000,      // ~4 MiB
        2'500'000,      // ~10 MiB
        5'000'000,      // ~20 MiB
        l3Elements,     // 36 MiB, L3
        12'000'000,     // ~48 MiB
        20'000'000,     // ~80 MiB
        40'000'000,     // ~160 MiB
        64'000'000      // ~256 MiB
    };

    constexpr std::size_t accessesPerRepeat = 5'000'000;
    constexpr std::size_t repeats = 5;

    std::mt19937_64 generator(42);

    CsvWriter csv(outputPath);
    csv.writeRow(
    "container",
    "operation",
    "size",
    "working_set_bytes",
    "repeat",
    "access_count",
    "avg_time_ns",
    "checksum"
    );

    for (const std::size_t size : sizes) {
        std::vector<int> data(size);
        std::iota(data.begin(), data.end(), 0);

        std::uniform_int_distribution<std::size_t> distribution(0, size - 1);

        std::vector<std::size_t> indexes(accessesPerRepeat);
        for (std::size_t& index : indexes) {
            index = distribution(generator);
        }

        for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
            std::int64_t checksum = 0;

            const auto start = std::chrono::steady_clock::now();

            for (const std::size_t index : indexes) {
                checksum += data[index];
            }

            const auto finish = std::chrono::steady_clock::now();

            globalSink += checksum;

            const double totalTimeNs = durationToNanoseconds(start, finish);
            const double averageTimeNs =
                totalTimeNs / static_cast<double>(accessesPerRepeat);

            csv.writeRow(
 		   "vector",
 		   "random_access",
  		  size,
  		  size * sizeof(int),
   		 repeat,
   		 accessesPerRepeat,
   		 averageTimeNs,
    		checksum
    	    );
        }
    }
}

void runVectorInsertBenchmark(
    const std::filesystem::path& outputPath
) {
    const std::vector<std::size_t> sizes = {
        1'000,
        3'000,
        10'000,
        30'000,
        100'000,
        300'000,
        1'000'000,
        2'500'000
    };

    constexpr std::size_t repeats = 50;

    std::mt19937_64 generator(43);

    CsvWriter csv(outputPath);
    csv.writeRow(
        "container",
        "operation",
        "size",
        "repeat",
        "position",
        "time_ns",
        "checksum"
    );

    for (const std::size_t size : sizes) {
        std::uniform_int_distribution<std::size_t> positionDistribution(0, size);

        for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
            std::vector<int> data;
            data.reserve(size + 1);
            data.resize(size);
            std::iota(data.begin(), data.end(), 0);

            const std::size_t position = positionDistribution(generator);

            const auto start = std::chrono::steady_clock::now();

            data.insert(
                data.begin() + static_cast<std::ptrdiff_t>(position),
                -1
            );

            const auto finish = std::chrono::steady_clock::now();

            const double timeNs = durationToNanoseconds(start, finish);

            const std::int64_t checksum =
                static_cast<std::int64_t>(data[position]) +
                static_cast<std::int64_t>(data.size());

            globalSink += checksum;

            csv.writeRow(
                "vector",
                "insert",
                size,
                repeat,
                position,
                timeNs,
                checksum
            );
        }
    }
}

void runVectorEraseBenchmark(
    const std::filesystem::path& outputPath
) {
    const std::vector<std::size_t> sizes = {
        1'000,
        3'000,
        10'000,
        30'000,
        100'000,
        300'000,
        1'000'000,
        2'500'000
    };

    constexpr std::size_t repeats = 50;

    std::mt19937_64 generator(44);

    CsvWriter csv(outputPath);
    csv.writeRow(
        "container",
        "operation",
        "size",
        "repeat",
        "position",
        "time_ns",
        "checksum"
    );

    for (const std::size_t size : sizes) {
        std::uniform_int_distribution<std::size_t> positionDistribution(0, size - 1);

        for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
            std::vector<int> data(size);
            std::iota(data.begin(), data.end(), 0);

            const std::size_t position = positionDistribution(generator);

            const auto start = std::chrono::steady_clock::now();

            data.erase(
                data.begin() + static_cast<std::ptrdiff_t>(position)
            );

            const auto finish = std::chrono::steady_clock::now();

            const double timeNs = durationToNanoseconds(start, finish);

            std::int64_t checksum = static_cast<std::int64_t>(data.size());

            if (!data.empty()) {
                checksum += data[position % data.size()];
            }

            globalSink += checksum;

            csv.writeRow(
                "vector",
                "erase",
                size,
                repeat,
                position,
                timeNs,
                checksum
            );
        }
    }
}

void runPushFrontBenchmark(
    const std::filesystem::path& outputPath
) {
    const std::vector<std::size_t> sizes = {
        1'000,
        3'000,
        10'000,
        30'000,
        100'000,
        300'000
    };

    constexpr std::size_t repeats = 5'000;

    CsvWriter csv(outputPath);
    csv.writeRow(
        "container",
        "operation",
        "size",
        "repeat",
        "time_ns",
        "checksum"
    );

    measurePushFrontForContainer<std::list<int>>(
        csv,
        "list",
        sizes,
        repeats
    );

    measurePushFrontForContainer<std::forward_list<int>>(
        csv,
        "forward_list",
        sizes,
        repeats
    );
}

void runPopFrontBenchmark(
    const std::filesystem::path& outputPath
) {
    const std::vector<std::size_t> sizes = {
        1'000,
        3'000,
        10'000,
        30'000,
        100'000,
        300'000
    };

    constexpr std::size_t repeats = 5'000;

    CsvWriter csv(outputPath);
    csv.writeRow(
        "container",
        "operation",
        "size",
        "repeat",
        "time_ns",
        "checksum"
    );

    measurePopFrontForContainer<std::list<int>>(
        csv,
        "list",
        sizes,
        repeats
    );

    measurePopFrontForContainer<std::forward_list<int>>(
        csv,
        "forward_list",
        sizes,
        repeats
    );
}


void runTreeInsertBenchmark(
    const std::filesystem::path& outputPath
) {
    const std::vector<std::size_t> sizes = {
        1'000,
        3'000,
        10'000,
        30'000,
        100'000,
        300'000
    };

    constexpr std::size_t repeats = 30;

    CsvWriter csv(outputPath);
    csv.writeRow(
        "container",
        "operation",
        "size",
        "repeat",
        "key",
        "time_ns",
        "checksum"
    );

    measureTreeInsertForContainer<std::set<int>>(
        csv,
        "set",
        sizes,
        repeats,
        [](int key) {
            return key;
        }
    );

    measureTreeInsertForContainer<std::multiset<int>>(
        csv,
        "multiset",
        sizes,
        repeats,
        [](int key) {
            return key;
        }
    );

    measureTreeInsertForContainer<std::map<int, int>>(
        csv,
        "map",
        sizes,
        repeats,
        [](int key) {
            return std::make_pair(key, key);
        }
    );

    measureTreeInsertForContainer<std::multimap<int, int>>(
        csv,
        "multimap",
        sizes,
        repeats,
        [](int key) {
            return std::make_pair(key, key);
        }
    );
}

void runTraversalBenchmark(
    const std::filesystem::path& outputPath
) {
    const std::vector<std::size_t> sizes = {
        1'000,
        3'000,
        10'000,
        30'000,
        100'000,
        300'000
    };

    constexpr std::size_t repeats = 20;

    CsvWriter csv(outputPath);
    csv.writeRow(
        "container",
        "operation",
        "size",
        "repeat",
        "total_time_ns",
        "avg_time_per_element_ns",
        "checksum"
    );

    measureTraversalForContainer<std::vector<int>>(
        csv,
        "vector",
        sizes,
        repeats,
        [](std::vector<int>& data, std::size_t size) {
            data.reserve(size);

            for (std::size_t i = 0; i < size; ++i) {
                data.push_back(static_cast<int>(i));
            }
        },
        [](int value) {
            return static_cast<std::int64_t>(value);
        }
    );

    measureTraversalForContainer<std::list<int>>(
        csv,
        "list",
        sizes,
        repeats,
        [](std::list<int>& data, std::size_t size) {
            for (std::size_t i = 0; i < size; ++i) {
                data.push_back(static_cast<int>(i));
            }
        },
        [](int value) {
            return static_cast<std::int64_t>(value);
        }
    );

    measureTraversalForContainer<std::forward_list<int>>(
        csv,
        "forward_list",
        sizes,
        repeats,
        [](std::forward_list<int>& data, std::size_t size) {
            for (std::size_t i = 0; i < size; ++i) {
                data.push_front(static_cast<int>(i));
            }
        },
        [](int value) {
            return static_cast<std::int64_t>(value);
        }
    );

    measureTraversalForContainer<std::set<int>>(
        csv,
        "set",
        sizes,
        repeats,
        [](std::set<int>& data, std::size_t size) {
            for (std::size_t i = 0; i < size; ++i) {
                data.insert(static_cast<int>(i));
            }
        },
        [](int value) {
            return static_cast<std::int64_t>(value);
        }
    );

    measureTraversalForContainer<std::map<int, int>>(
        csv,
        "map",
        sizes,
        repeats,
        [](std::map<int, int>& data, std::size_t size) {
            for (std::size_t i = 0; i < size; ++i) {
                const int value = static_cast<int>(i);
                data.emplace(value, value);
            }
        },
        [](const std::pair<const int, int>& keyValue) {
            return static_cast<std::int64_t>(keyValue.second);
        }
    );
}

} // namespace lab
