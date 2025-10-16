#ifndef MMAP_UTILS_ARMA_HPP
#define MMAP_UTILS_ARMA_HPP

#include "memory_mapped_arma_matrix.hpp"
#include "mmap_utils.hpp"


/**
 * @brief Run demo: create, fill, write, read and sum over columns of a given
 * type using MemoryMappedArmaMatrix.
 *
 *  This function benchmarks the MemoryMappedArmaMatrix class of type `T`:
 * 1. Writes a file-backed matrix of shape (nrows, ncols) with generated values.
 * 2. Computes and prints column sums.
 * 3. Prints file size, read/write timings, and deletes the file.
 *
 * @tparam T Matrix element type (char, short, int, float, double,
 *  complex<float>, complex<double>).
 * @param type_name String label for console output.
 * @param nrows Number of matrix rows.
 * @param ncols Number of matrix columns.
 */
template <typename T>
void demo_type_arma(const std::string &type_name, std::size_t nrows,
                    std::size_t ncols) {
    std::string filename = "demo_matrix_" + type_name + ".bin";

    print_banner("MemoryMappedArmaMatrix", type_name);

    try {
        // Step 1: CREATE and WRITE to file
        std::cout << "Creating " << nrows << "x" << ncols << " matrix\n";
        {
            long long write_time = timeit([&]() {
                MemoryMappedArmaMatrix<T> mat(
                    filename, nrows, ncols,
                    MemoryMappedArmaMatrix<T>::Mode::ReadWrite);
                arma::Mat<T> arma_map = mat.get_mat_rw();
                for (std::size_t j = 0; j < ncols; ++j) {
                    for (std::size_t i = 0; i < nrows; ++i) {
                        arma_map.at(i, j) = generate_value<T>(i, j);
                    }
                }
            });

            auto filesize = nrows * ncols * sizeof(T);
            std::cout << " Write time: " << write_time << " ms\n";
            std::cout << " File size: " << (filesize / 1e9) << " GB\n\n";
        }

        // Step 2: READ and COMPUTE (out-of-core)
        std::cout << "Reading and computing column sums...\n";
        {
            using AccumType =
                std::conditional_t<std::is_integral_v<T> &&
                                       (sizeof(T) < sizeof(long long)),
                                   long long, T>;

            arma::Col<AccumType> col_sums(ncols, arma::fill::zeros);

            long long compute_time = timeit([&]() {
                MemoryMappedArmaMatrix<T> mmat(
                    filename, nrows, ncols,
                    MemoryMappedArmaMatrix<T>::Mode::ReadOnly);
                arma::Mat<T> arma_map = mmat.get_mat();
                for (std::size_t j = 0; j < ncols; ++j) {
                    for (std::size_t i = 0; i < nrows; ++i) {
                        col_sums[j] +=
                            static_cast<AccumType>(arma_map.at(i, j));
                    }
                }
            });

            if constexpr (std::is_same_v<T, float>) {
                std::cout << std::setprecision(8);
            }
            std::cout << " Read time: " << compute_time << " ms\n";
            std::cout << "First 5 column sums:\n";
            col_sums.head(5).t().raw_print(std::cout);
            std::cout << "\nLast 5 column sums:\n";
            col_sums.tail(5).t().raw_print(std::cout);
            std::cout << "\n";

            if (std::remove(filename.c_str()) != 0) {
                std::cerr << "Warning: Failed to remove file: " << filename
                          << "\n";
            } else {
                std::cout << "Temporary matrix file '" << filename
                          << "' deleted.\n";
            }
        }
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}

#endif
