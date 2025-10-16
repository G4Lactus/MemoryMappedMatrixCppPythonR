#ifndef MMAP_UTILS_EIGEN_HPP
#define MMAP_UTILS_EIGEN_HPP

#include "memory_mapped_eigen_matrix.hpp"
#include "mmap_utils.hpp"

/**
 * @brief Run demo: create, fill, write, read and sum over columns of a given
 * type.
 *
 *  This function benchmarks the MemoryMappedEigenMatrix class of type `T`:
 *  1. Write a file-backed matrix of shape (nrows, ncols) with generated values.
 *  2. Computes and prints column sums.
 *  3. Prints file size, read/write timings, and deletes the file.
 *
 * @tparam T Matrix element type (char, short, int, float, double,
 *  complex<float>, complex<double>).
 * @param type_name String for console output.
 * @param nrows Number of rows.
 * @param ncols Number of columns.
 */
template <typename T>
void demo_eigen_type(const std::string &type_name, std::size_t nrows,
                     std::size_t ncols) {

    std::string filename = "demo_matrix_" + type_name + ".bin";

    print_banner("MemoryMappedEigenMatrix", type_name);

    try {
        // Step 1: CREATE and WRITE to file
        std::cout << "Creating " << nrows << "x" << ncols << " matrix\n";
        {
            // Write phase
            long long write_time = timeit([&]() {
                MemoryMappedEigenMatrix<T> mat(
                    filename, nrows, ncols,
                    MemoryMappedEigenMatrix<T>::Mode::ReadWrite);

                auto map = mat.get_map_rw();

                for (std::size_t j{0}; j < ncols; ++j) {
                    for (std::size_t i{0}; i < nrows; ++i) {
                        map(i, j) = generate_value<T>(i, j);
                    }
                }
            });

            // File is automatically synced and closed when mmapped_write goes
            // out of scope
            auto filesize{nrows * ncols * sizeof(T)};
            std::cout << " Write time: " << write_time << " ms\n";
            std::cout << " File size: " << (filesize / 1e9) << " GB\n\n";
        }


        // Step 2: READ and COMPUTE from file (out-of-core)
        std::cout << "Reading and computing column sums...\n";
        {
            using AccumType =
                std::conditional_t<std::is_integral_v<T> &&
                                       (sizeof(T) < sizeof(long long)),
                                   long long, T>;

            Eigen::Matrix<AccumType, Eigen::Dynamic, 1> col_sums;

            long long compute_time = timeit([&]() {
                MemoryMappedEigenMatrix<T> mmat(
                    filename, nrows, ncols,
                    MemoryMappedEigenMatrix<T>::Mode::ReadOnly);
                auto map = mmat.get_map();

                col_sums.resize(ncols);
                col_sums.setZero();

                for (std::size_t j{0}; j < ncols; ++j) {
                    for (std::size_t i{0}; i < nrows; ++i) {
                        col_sums(j) += static_cast<AccumType>(map(i, j));
                    }
                }
            });

            if constexpr (std::is_same_v<T, float>) {
                std::cout << std::setprecision(8);
            }
            std::cout << " Read time: " << compute_time << " ms\n";
            std::cout << "First 5 column sums:\n"
                      << col_sums.head(5).transpose() << "\n\n";
            std::cout << "Last 5 column sums:\n"
                      << col_sums.tail(5).transpose() << "\n\n";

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
        return;
    }
}

#endif
