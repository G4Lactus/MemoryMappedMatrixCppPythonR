#ifndef MMAP_UTILS_HPP
#define MMAP_UTILS_HPP

#include <chrono>
#include <complex>
#include <iomanip>
#include <iostream>
#include <string>
#include <type_traits>

#include "mmap_utils.hpp"

/**
 * @brief Measure the execution time (in milliseconds (ms)) of a callable object
 * , e.g., a function.
 *
 * Usage:
 *  long long ms = timeit([](){/ * code to measure * /});
 *
 *@tparam Func Callable type (lambda or functions).
 *@param f Callable to benchmark.
 *@return Time in milliseconds as long long.
 */
template <typename Func>
long long timeit(Func &&f) {
    auto start = std::chrono::high_resolution_clock::now();
    f();
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start)
        .count();
}


/**
 * @brief Value generator for initializing a mapped matrix in demos.
 *
 * Produces sample values for different data types, using row and column
 * indices.
 * This provides a deterministic and type-appropriate matrix for benchmark.
 *
 * - For complex types, returns complex values (real: i * 0.1, imag: j * 0.01).
 * - For char, returns (i + j) % 128 (prevent overflow).
 * - For short, returns (i + j) % 1000 (prevent overflow).
 * - For int, returns i + j * 10.
 * - For float/double, returns 0.1 * i + 0.01 * j.
 *
 * @tparam T Matrix element type.
 * @param i Row index.
 * @param j Column index.
 *
 * @return Value of type T for matrix at (i, j).
 */
template <typename T>
inline T generate_value(std::size_t i, std::size_t j) {
    if constexpr (std::is_same_v<T, std::complex<float>> ||
                  std::is_same_v<T, std::complex<double>>) {
        // Complex types - this block ONLY compiles for complex
        using RealType = typename T::value_type;
        return T(static_cast<RealType>(i) * 0.1,
                 static_cast<RealType>(j) * 0.01);

    } else if constexpr (std::is_same_v<T, char>) { // char
        // Modulo to prevent overflow for char and short
        return static_cast<T>((i + j) % 128);
    } else if constexpr (std::is_same_v<T, short>) { // short
        return static_cast<T>((i + j) % 1000);
    } else if constexpr (std::is_integral_v<T>) { // int
        return static_cast<T>(i + j * 10);
    } else { // float, double
        return static_cast<T>(0.1 * i + 0.01 * j);
    }
}


/**
 * @brief Utility function to pring nicely formatted console banners.
 *
 * Outputs a centered label surrounded by "=" lines.
 *
 * @param datatype String of the container type under test.
 * @param label String of the data type under test.
 * @param width Positve integer for formatting offeset.
 *
 * @throws std::invalid_argument if width <= 0.
 *
 * @example
 * print_banner("MemoryMappedEigenMatrix", "float");
 */
void print_banner(const std::string &datatype, const std::string &label,
                  int width = 48) {

    if (width <= 0) {
        throw std::invalid_argument("Banner width must be strictly positive.");
    }

    std::string msg = "Testing " + datatype + " " + label;
    int banner_width = std::max(width, static_cast<int>(msg.size()) + 4);
    std::string border(banner_width, '=');

    std::cout << "\n" << border << "\n";

    // Center the label
    int pad = (banner_width - static_cast<int>(msg.size())) / 2;
    std::cout << std::string(pad, ' ') << msg << "\n";
    std::cout << border << "\n";
}

#endif // End of MMAP_UTILS_HPP
