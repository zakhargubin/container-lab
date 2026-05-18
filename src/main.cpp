#include "Benchmarks.hpp"

#include <exception>
#include <filesystem>
#include <iostream>

int main() {
    try {
        const std::filesystem::path rawResultsDir = "results/raw";

        lab::runVectorCapacityBenchmark(
            rawResultsDir / "vector_capacity.csv",
            10000
        );

        lab::runVectorRandomAccessBenchmark(
            rawResultsDir / "random_access.csv"
        );

        lab::runVectorInsertBenchmark(
	    rawResultsDir / "vector_insert.csv"
        );

	lab::runVectorEraseBenchmark(
    	    rawResultsDir / "vector_erase.csv"
	);

	lab::runPushFrontBenchmark(
    	    rawResultsDir / "push_front.csv"
	);

	lab::runPopFrontBenchmark(
  	    rawResultsDir / "pop_front.csv"
	);

	lab::runTreeInsertBenchmark(
  	    rawResultsDir / "tree_insert.csv"
	);

	lab::runTraversalBenchmark(
    	    rawResultsDir / "traversal.csv"
	);

        std::cout << "Benchmarks finished successfully.\n";
        std::cout << "Generated: results/raw/vector_capacity.csv\n";
        std::cout << "Generated: results/raw/random_access.csv\n";
        std::cout << "Generated: results/raw/vector_insert.csv\n";
	std::cout << "Generated: results/raw/vector_erase.csv\n";
	std::cout << "Generated: results/raw/push_front.csv\n";
	std::cout << "Generated: results/raw/pop_front.csv\n";
	std::cout << "Generated: results/raw/tree_insert.csv\n";
	std::cout << "Generated: results/raw/traversal.csv\n";

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
