/**
 * @file demo_mem_map_eigen.cpp
 * @brief Demo and benchmarks for a cross-platform memory-mapped eigen matrix
 *  class.
 *
 * @version 0.1
 */
#include "memory_mapped_arma_matrix.hpp"
#include "memory_mapped_eigen_matrix.hpp"
#include "mmap_utils.hpp"


/**
 * @brief Demonstrates demo_type_eigen for all supported data types.
 *
 */
void demo_all_eigen_types() {

    const std::size_t nrows{10'000};
    const std::size_t ncols{10'000};

    std::cout << "========================================================\n";
    std::cout << "Cross-Platform Templated Memory-Mapped Eigen Matrix Demo\n";
    std::cout << "========================================================\n";

    // Real types
    demo_type_eigen<char>("char", nrows, ncols);
    demo_type_eigen<short>("short", nrows, ncols);
    demo_type_eigen<int>("int", nrows, ncols);
    demo_type_eigen<float>("float", nrows, ncols);
    demo_type_eigen<double>("double", nrows, ncols);

    // Complex types
    demo_type_eigen<std::complex<float>>("complex", nrows, ncols);
    demo_type_eigen<std::complex<double>>("complex", nrows, ncols);

    std::cout << "\n\n";
}


/**
 * @brief Demonstrates demo_type_arma for all supported data types.
 *
 */
void demo_all_arma_types() {
    const std::size_t nrows = 10000;
    const std::size_t ncols = 10000;

    std::cout << "========================================================\n";
    std::cout << "Cross-Platform Templated Memory-Mapped Arma Matrix Demo\n";
    std::cout << "========================================================\n";

    // Real types
    demo_type_arma<char>("char", nrows, ncols);
    demo_type_arma<short>("short", nrows, ncols);
    demo_type_arma<int>("int", nrows, ncols);
    demo_type_arma<float>("float", nrows, ncols);
    demo_type_arma<double>("double", nrows, ncols);

    // Complex types
    demo_type_arma<std::complex<float>>("complex", nrows, ncols);
    demo_type_arma<std::complex<double>>("complex", nrows, ncols);
    std::cout << "\n\n";
}


// MAIN
// ================================
int main() {

    demo_all_eigen_types();

    demo_all_arma_types();

    return 0;
}
