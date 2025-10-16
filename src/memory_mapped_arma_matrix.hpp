/**
 * @file memory_mapped_arma_matrix.hpp
 *
 * @brief Cross-platform memory-mapped matrix supporting the Armadillo
 *  C++ library.
 *
 * Provides a template-based memory-mapped matrix class for use with
 *  Armadillo matrices.
 * Supports out-of-core data access for large datasets, works on Windows and
 *  Unix-like operating systems, and supports arithmetic and complex data types
 * (std::complex<float>, std::complex<double>).
 *
 * @note Armadillo matrices are column-major by default.
 */

#ifndef MEMORY_MAPPED_ARMA_MATRIX_HPP
#define MEMORY_MAPPED_ARMA_MATRIX_HPP

// ============================================================
// Platform-Independent Standard Library Headers
// ============================================================
#include <chrono>
#include <complex>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>

// ============================================================
// Platform-Independent Third-Party Headers
// ============================================================
#include <armadillo>

// ============================================================
// Platform-Specific System Headers
// ============================================================
#ifdef _WIN32
#include <windows.h>
#else
#include <cstring>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

/**
 * @brief Memory-mapped matrix for Armadillo library, cross-platform.
 *
 * @tparam T Element type (char, short, int, float, double, std::complex<float>,
 *  std::complex<double>)
 *
 * @note The mapped Armadillo matrix is always interpreted as column-major.
 * @note Write mode is not thread-safe, use mutex/guards or avoid data races.
 */
template <typename T>
class MemoryMappedArmaMatrix {

    static_assert(std::is_arithmetic<T>::value ||
                      std::is_same<T, std::complex<float>>::value ||
                      std::is_same<T, std::complex<double>>::value,
                  "T must be arithmetic or std::complex<float/double>");

public:
    enum class Mode {
        ReadOnly, // Read-only access (MAP_PRIVATE on Unix, FILE_MAP_READ on Windows)
        ReadWrite // Read-write access (MAP_SHARED on Unix, FILE_MAP_WRITE on Windows)
    };
    using Scalar = T;

private:
#ifdef _WIN32
    HANDLE hFile;
    HANDLE hMapping;
    void *mapped_data;
#else
    int fd;
    void *mapped_data;
    std::size_t file_size;
#endif
    std::size_t nrows_;
    std::size_t ncols_;
    Mode mode_;

public:
    /**
     * @brief Construct a new MemoryMappedArmaMatrix mapping a file as a matrix.
     * @param filename Path to the binary file.
     * @param nrows Number of rows.
     * @param ncols Number of columns.
     * @param mode Access mode (ReadWrite or ReadOnly).
     * @throws std::runtime_error on file or mmap error.
     */
    MemoryMappedArmaMatrix(const std::string &filename, std::size_t nrows,
                           std::size_t ncols, Mode mode = Mode::ReadOnly);

    ~MemoryMappedArmaMatrix();

    // Disable copy and assignment
    MemoryMappedArmaMatrix(const MemoryMappedArmaMatrix &) = delete;
    MemoryMappedArmaMatrix &operator=(const MemoryMappedArmaMatrix &) = delete;

    /**
     * @brief Get a read-only Armadillo matrix view of the mapped data.
     *
     * The user should ensure this view does not outlive the
     * MemoryMappedArmaMatrix object.
     * The matrix is column-major; no copy occurs.
     *
     * @return arma::Mat<T> (const view, owning data stays with the mapping object)
     */
    arma::Mat<T> get_mat() const {
        // We set copy_aux_mem=false (do not copy data),
        // strict=true (do not free on destruction)
        return arma::Mat<T>(static_cast<T *>(mapped_data), nrows_, ncols_,
                            false, true);
    }

    /**
     * @brief Get a writable Armadillo matrix view of the mapped data
     * (Write mode only).
     *
     * @throws std::runtime_error if called on ReadOnly matrix.
     *
     * @return arma::Mat<T> (mutably mapped, no copy)
     */
    arma::Mat<T> get_mat_rw() {
        if (mode_ != Mode::ReadWrite) {
            throw std::runtime_error(
                "Cannot get writable matrix in ReadOnly mode");
        }
        return arma::Mat<T>(static_cast<T *>(mapped_data), nrows_, ncols_,
                            false, true);
    }

    /**
     * @brief Create a memory-mapped Armadillo matrix file from a raw contiguous
     *  memory array.
     *
     * Generic method for writing from any column-major matrix
     * (Armadillo, xtensor, eigen, C arrays).
     * Writes matrix data to disk via memory mapping, then returns a
     * `MemoryMappedArmaMatrix` for out-of-core use.
     *
     * @param filename Path where the binary file will be created.
     * @param data_ptr Pointer to contiguous matrix data.
     * @param nrows Number of rows.
     * @param ncols Number of columns.
     * @param return_mode Memory-mapped access mode, ReadOnly (default) or ReadWrite.
     *
     * @return MemoryMappedArmaMatrix object providing a view of the file.
     * @throws std::runtime_error on pointer, file, or sync failure.
     *
     * @note Data must be column-major, matching Armadillo layout.
     * @note User must ensure data_ptr points to at least `nrows * ncols * sizeof(T)` bytes.
     *
     * @example
     * /// Armadillo
     * arma::mat X(1000, 500);
     * auto mmap = MemoryMappedArmaMatrix<double>::create_from_ptr("armaX.bin", X.memptr(), X.n_rows, X.n_cols);
     *
     * /// Eigen
     * Eigen::MatrixXd Y(1000, 500);
     * auto mmap2 = MemoryMappedArmaMatrix<double>::create_from_ptr("eigenY.bin", Y.data(), Y.rows(), Y.cols());
     *
     * /// Raw Array
     * double* my_data = new double[1000 * 500];
     * auto mmap =MemoryMappedArmaMatrix<float>::create_from_ptr("raw.bin", arr, nrows, ncols);
     */
    static MemoryMappedArmaMatrix<T> create_from_ptr(
        const std::string &filename, const T *data_ptr, std::size_t nrows,
        std::size_t ncols, Mode return_mode = Mode::ReadOnly);

    std::size_t nrows() const {
        return nrows_;
    }
    std::size_t ncols() const {
        return ncols_;
    }
    const void *data() const {
        return mapped_data;
    }
    Mode mode() const {
        return mode_;
    }
    std::size_t size_bytes() const {
        return nrows_ * ncols_ * sizeof(T);
    }

    static constexpr const char *type_name() {
        if (std::is_same<T, char>::value) return "char";
        if (std::is_same<T, short>::value) return "short";
        if (std::is_same<T, int>::value) return "int";
        if (std::is_same<T, float>::value) return "float";
        if (std::is_same<T, double>::value) return "double";
        if (std::is_same<T, std::complex<float>>::value)
            return "complex<float>";
        if (std::is_same<T, std::complex<double>>::value)
            return "complex<double>";
        return "unknown";
    }
};

// Implementation

template <typename T>
MemoryMappedArmaMatrix<T>::MemoryMappedArmaMatrix(const std::string &filename,
                                                  std::size_t nrows,
                                                  std::size_t ncols, Mode mode)
    : nrows_(nrows), ncols_(ncols), mode_(mode) {

#ifdef _WIN32
    DWORD access = (mode == Mode::ReadOnly) ? GENERIC_READ
                                            : (GENERIC_READ | GENERIC_WRITE);
    DWORD creation = (mode == Mode::ReadWrite) ? CREATE_ALWAYS : OPEN_EXISTING;
    DWORD protect = (mode == Mode::ReadOnly) ? PAGE_READONLY : PAGE_READWRITE;
    DWORD map_access =
        (mode == Mode::ReadOnly) ? FILE_MAP_READ : FILE_MAP_WRITE;

    hFile = CreateFileA(filename.c_str(), access, 0, NULL, creation,
                        FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        throw std::runtime_error("Failed to open/create file: " + filename);

    ULONGLONG byte_size = static_cast<ULONGLONG>(nrows_) * ncols_ * sizeof(T);

    if (mode == Mode::ReadWrite) {
        LARGE_INTEGER size;
        size.QuadPart = byte_size;
        hMapping = CreateFileMappingA(hFile, NULL, protect, size.HighPart,
                                      size.LowPart, NULL);
    } else {
        hMapping = CreateFileMapping(hFile, NULL, protect, 0, 0, NULL);
    }

    if (!hMapping) {
        CloseHandle(hFile);
        throw std::runtime_error("Failed to create file mapping");
    }

    mapped_data = MapViewOfFile(hMapping, map_access, 0, 0, 0);
    if (!mapped_data) {
        CloseHandle(hMapping);
        CloseHandle(hFile);
        throw std::runtime_error("Failed to map view of file");
    }
#else
    int flags =
        (mode == Mode::ReadOnly) ? O_RDONLY : (O_RDWR | O_CREAT | O_TRUNC);
    int prot = (mode == Mode::ReadOnly) ? PROT_READ : (PROT_READ | PROT_WRITE);
    int map_flags = (mode == Mode::ReadOnly) ? MAP_PRIVATE : MAP_SHARED;

    fd = open(filename.c_str(), flags, 0666);
    if (fd == -1)
        throw std::runtime_error("Failed to open/create file: " + filename +
                                 std::string(strerror(errno)) +
                                 " (errno=" + std::to_string(errno) + ")");

    file_size = nrows_ * ncols_ * sizeof(T);

    if (mode == Mode::ReadWrite) {
        if (ftruncate(fd, file_size) == -1) {
            close(fd);
            throw std::runtime_error("Failed to resize file with ftruncate: " +
                                     std::string(strerror(errno)));
        }
    }

    mapped_data = mmap(nullptr, file_size, prot, map_flags, fd, 0);
    if (mapped_data == MAP_FAILED) {
        close(fd);
        throw std::runtime_error("Failed to mmap file: " +
                                 std::string(strerror(errno)));
    }
#endif
}

template <typename T>
MemoryMappedArmaMatrix<T>::~MemoryMappedArmaMatrix() {
#ifdef _WIN32
    if (mapped_data) UnmapViewOfFile(mapped_data);
    if (hMapping) CloseHandle(hMapping);
    if (hFile) CloseHandle(hFile);
#else
    if (mapped_data != MAP_FAILED) {
        if (mode_ == Mode::ReadWrite) {
            msync(mapped_data, file_size, MS_SYNC);
        }
        munmap(mapped_data, file_size);
    }
    if (fd != -1) close(fd);
#endif
}


template <typename T>
MemoryMappedArmaMatrix<T> MemoryMappedArmaMatrix<T>::create_from_ptr(
    const std::string &filename, const T *data_ptr, std::size_t nrows,
    std::size_t ncols, MemoryMappedArmaMatrix<T>::Mode return_mode) {

    if (!data_ptr) {
        throw std::runtime_error("Null pointer provided to create_from_ptr");
    }
    std::size_t byte_size = nrows * ncols * sizeof(T);

    {
        MemoryMappedArmaMatrix<T> temp(filename, nrows, ncols, Mode::ReadWrite);
        void *mapped_ptr = const_cast<void *>(temp.data());
        std::memcpy(mapped_ptr, data_ptr, byte_size);

#ifndef _WIN32
        if (msync(mapped_ptr, byte_size, MS_SYNC) == -1) {
            throw std::runtime_error("Failed to sync data: " +
                                     std::string(strerror(errno)));
        }
#else
        if (!FlushViewOfFile(mapped_ptr, byte_size)) {
            throw std::runtime_error("Failed to flush data to disk");
        }
#endif
    }
    return MemoryMappedArmaMatrix<T>(filename, nrows, ncols, return_mode);
}

#endif // MEMORY_MAPPED_ARMA_MATRIX_HPP
