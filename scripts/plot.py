from pathlib import Path
import csv
from collections import defaultdict

import matplotlib.pyplot as plt


ROOT_DIR = Path(__file__).resolve().parents[1]
RAW_DIR = ROOT_DIR / "results" / "raw"
PLOTS_DIR = ROOT_DIR / "results" / "plots"

INT_SIZE_BYTES = 4

CACHE_SIZES_BYTES = {
    "L1d": 48 * 1024,
    "L2": 2048 * 1024,
    "L3": 36864 * 1024,
}


def format_bytes(size_bytes: int) -> str:
    if size_bytes >= 1024 * 1024:
        return f"{size_bytes / (1024 * 1024):.0f} MiB"

    if size_bytes >= 1024:
        return f"{size_bytes / 1024:.0f} KiB"

    return f"{size_bytes} B"


def read_vector_capacity_csv(path: Path):
    iterations = []
    sizes = []
    capacities = []

    with path.open("r", encoding="utf-8", newline="") as file:
        reader = csv.DictReader(file)

        for row in reader:
            iterations.append(int(row["iteration"]))
            sizes.append(int(row["size"]))
            capacities.append(int(row["capacity"]))

    return iterations, sizes, capacities


def read_rows(path: Path):
    with path.open("r", encoding="utf-8", newline="") as file:
        reader = csv.DictReader(file)
        return list(reader)


def plot_vector_capacity():
    input_path = RAW_DIR / "vector_capacity.csv"
    output_path = PLOTS_DIR / "vector_capacity.png"

    if not input_path.exists():
        raise FileNotFoundError(f"Input CSV file not found: {input_path}")

    iterations, sizes, capacities = read_vector_capacity_csv(input_path)

    PLOTS_DIR.mkdir(parents=True, exist_ok=True)

    plt.figure(figsize=(10, 6))

    plt.plot(iterations, sizes, label="size")
    plt.plot(iterations, capacities, label="capacity")

    plt.title("std::vector: size and capacity during push_back")
    plt.xlabel("Iteration i")
    plt.ylabel("Number of elements")

    plt.grid(True)
    plt.legend()
    plt.tight_layout()

    plt.savefig(output_path, dpi=200)
    plt.close()

    print(f"Generated: {output_path}")


def plot_random_access():
    input_path = RAW_DIR / "random_access.csv"
    output_path = PLOTS_DIR / "random_access.png"

    if not input_path.exists():
        raise FileNotFoundError(f"Input CSV file not found: {input_path}")

    rows = read_rows(input_path)

    times_by_size = defaultdict(list)

    for row in rows:
        size = int(row["size"])
        avg_time_ns = float(row["avg_time_ns"])
        times_by_size[size].append(avg_time_ns)

    sizes = sorted(times_by_size.keys())
    average_times = [
        sum(times_by_size[size]) / len(times_by_size[size])
        for size in sizes
    ]

    PLOTS_DIR.mkdir(parents=True, exist_ok=True)

    plt.figure(figsize=(10, 6))

    plt.plot(
        sizes,
        average_times,
        marker="o",
        label="std::vector random access"
    )

    for cache_name, cache_size_bytes in CACHE_SIZES_BYTES.items():
        cache_elements = cache_size_bytes // INT_SIZE_BYTES

        if min(sizes) <= cache_elements <= max(sizes):
            plt.axvline(
                cache_elements,
                linestyle="--",
                linewidth=1,
                label=(
                    f"{cache_name}: "
                    f"{format_bytes(cache_size_bytes)} "
                    f"≈ {cache_elements:,} int"
                ).replace(",", " ")
            )

    plt.title("std::vector: average random access time and CPU cache sizes")
    plt.xlabel("Vector size, elements of int")
    plt.ylabel("Average access time, ns")

    plt.xscale("log")

    plt.grid(True, which="both")
    plt.legend()
    plt.tight_layout()

    plt.savefig(output_path, dpi=200)
    plt.close()

    print(f"Generated: {output_path}")

def plot_vector_insert():
    input_path = RAW_DIR / "vector_insert.csv"
    output_path = PLOTS_DIR / "vector_insert.png"

    if not input_path.exists():
        raise FileNotFoundError(f"Input CSV file not found: {input_path}")

    rows = read_rows(input_path)

    times_by_size = defaultdict(list)

    for row in rows:
        size = int(row["size"])
        time_ns = float(row["time_ns"])
        times_by_size[size].append(time_ns)

    sizes = sorted(times_by_size.keys())
    average_times = [
        sum(times_by_size[size]) / len(times_by_size[size])
        for size in sizes
    ]

    PLOTS_DIR.mkdir(parents=True, exist_ok=True)

    plt.figure(figsize=(10, 6))

    plt.plot(sizes, average_times, marker="o", label="std::vector")

    plt.title("std::vector: average insert time at random position")
    plt.xlabel("Vector size")
    plt.ylabel("Average insertion time, ns")

    # plt.xscale("log")

    plt.grid(True)
    plt.legend()
    plt.tight_layout()

    plt.savefig(output_path, dpi=200)
    plt.close()

    print(f"Generated: {output_path}")

def plot_vector_erase():
    input_path = RAW_DIR / "vector_erase.csv"
    output_path = PLOTS_DIR / "vector_erase.png"

    if not input_path.exists():
        raise FileNotFoundError(f"Input CSV file not found: {input_path}")

    rows = read_rows(input_path)

    times_by_size = defaultdict(list)

    for row in rows:
        size = int(row["size"])
        time_ns = float(row["time_ns"])
        times_by_size[size].append(time_ns)

    sizes = sorted(times_by_size.keys())
    average_times = [
        sum(times_by_size[size]) / len(times_by_size[size])
        for size in sizes
    ]

    PLOTS_DIR.mkdir(parents=True, exist_ok=True)

    plt.figure(figsize=(10, 6))

    plt.plot(sizes, average_times, marker="o", label="std::vector")

    plt.title("std::vector: average erase time at random position")
    plt.xlabel("Vector size")
    plt.ylabel("Average erase time, ns")

    plt.grid(True)
    plt.legend()
    plt.tight_layout()

    plt.savefig(output_path, dpi=200)
    plt.close()

    print(f"Generated: {output_path}")

def plot_push_front():
    input_path = RAW_DIR / "push_front.csv"
    output_path = PLOTS_DIR / "push_front.png"

    if not input_path.exists():
        raise FileNotFoundError(f"Input CSV file not found: {input_path}")

    rows = read_rows(input_path)

    times_by_container_and_size = defaultdict(lambda: defaultdict(list))

    for row in rows:
        container = row["container"]
        size = int(row["size"])
        time_ns = float(row["time_ns"])

        times_by_container_and_size[container][size].append(time_ns)

    PLOTS_DIR.mkdir(parents=True, exist_ok=True)

    plt.figure(figsize=(10, 6))

    for container, times_by_size in times_by_container_and_size.items():
        sizes = sorted(times_by_size.keys())
        average_times = [
            sum(times_by_size[size]) / len(times_by_size[size])
            for size in sizes
        ]

        plt.plot(sizes, average_times, marker="o", label=f"std::{container}")

    plt.title("Average push_front time")
    plt.xlabel("Container size")
    plt.ylabel("Average push_front time, ns")

    plt.ylim(bottom=0)

    plt.grid(True)
    plt.legend()
    plt.tight_layout()

    plt.savefig(output_path, dpi=200)
    plt.close()

    print(f"Generated: {output_path}")

def plot_pop_front():
    input_path = RAW_DIR / "pop_front.csv"
    output_path = PLOTS_DIR / "pop_front.png"

    if not input_path.exists():
        raise FileNotFoundError(f"Input CSV file not found: {input_path}")

    rows = read_rows(input_path)

    times_by_container_and_size = defaultdict(lambda: defaultdict(list))

    for row in rows:
        container = row["container"]
        size = int(row["size"])
        time_ns = float(row["time_ns"])

        times_by_container_and_size[container][size].append(time_ns)

    PLOTS_DIR.mkdir(parents=True, exist_ok=True)

    plt.figure(figsize=(10, 6))

    for container, times_by_size in times_by_container_and_size.items():
        sizes = sorted(times_by_size.keys())
        average_times = [
            sum(times_by_size[size]) / len(times_by_size[size])
            for size in sizes
        ]

        plt.plot(sizes, average_times, marker="o", label=f"std::{container}")

    plt.title("Average pop_front time")
    plt.xlabel("Container size")
    plt.ylabel("Average pop_front time, ns")

    plt.ylim(bottom=0)

    plt.grid(True)
    plt.legend()
    plt.tight_layout()

    plt.savefig(output_path, dpi=200)
    plt.close()

    print(f"Generated: {output_path}")

def plot_tree_insert():
    input_path = RAW_DIR / "tree_insert.csv"
    output_path = PLOTS_DIR / "tree_insert.png"

    if not input_path.exists():
        raise FileNotFoundError(f"Input CSV file not found: {input_path}")

    rows = read_rows(input_path)

    times_by_container_and_size = defaultdict(lambda: defaultdict(list))

    for row in rows:
        container = row["container"]
        size = int(row["size"])
        time_ns = float(row["time_ns"])

        times_by_container_and_size[container][size].append(time_ns)

    PLOTS_DIR.mkdir(parents=True, exist_ok=True)

    plt.figure(figsize=(10, 6))

    preferred_order = ["set", "map", "multiset", "multimap"]

    for container in preferred_order:
        if container not in times_by_container_and_size:
            continue

        times_by_size = times_by_container_and_size[container]
        sizes = sorted(times_by_size.keys())
        average_times = [
            sum(times_by_size[size]) / len(times_by_size[size])
            for size in sizes
        ]

        plt.plot(sizes, average_times, marker="o", label=f"std::{container}")

    plt.title("Average insert time for tree containers")
    plt.xlabel("Container size")
    plt.ylabel("Average insert time, ns")

    plt.ylim(bottom=0)

    plt.xscale("log")

    plt.grid(True)
    plt.legend()
    plt.tight_layout()

    plt.savefig(output_path, dpi=200)
    plt.close()

    print(f"Generated: {output_path}")

def plot_traversal():
    input_path = RAW_DIR / "traversal.csv"
    output_path = PLOTS_DIR / "traversal.png"

    if not input_path.exists():
        raise FileNotFoundError(f"Input CSV file not found: {input_path}")

    rows = read_rows(input_path)

    times_by_container_and_size = defaultdict(lambda: defaultdict(list))

    for row in rows:
        container = row["container"]
        size = int(row["size"])
        total_time_ns = float(row["total_time_ns"])

        times_by_container_and_size[container][size].append(total_time_ns)

    PLOTS_DIR.mkdir(parents=True, exist_ok=True)

    plt.figure(figsize=(10, 6))

    preferred_order = [
        "vector",
        "forward_list",
        "list",
        "set",
        "map",
    ]

    for container in preferred_order:
        if container not in times_by_container_and_size:
            continue

        times_by_size = times_by_container_and_size[container]
        sizes = sorted(times_by_size.keys())
        average_times = [
            sum(times_by_size[size]) / len(times_by_size[size])
            for size in sizes
        ]

        plt.plot(sizes, average_times, marker="o", label=f"std::{container}")

    plt.title("Average full traversal time")
    plt.xlabel("Container size")
    plt.ylabel("Average traversal time, ns")

    plt.ylim(bottom=0)

    plt.grid(True)
    plt.legend()
    plt.tight_layout()

    plt.savefig(output_path, dpi=200)
    plt.close()

    print(f"Generated: {output_path}")

def main():
    plot_vector_capacity()
    plot_random_access()
    plot_vector_insert()
    plot_vector_erase()
    plot_push_front()
    plot_pop_front()
    plot_tree_insert()
    plot_traversal()

if __name__ == "__main__":
    main()
