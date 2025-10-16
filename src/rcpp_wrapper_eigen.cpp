#include "memory_mapped_eigen_matrix.hpp"
#include "mmap_utils_eigen.hpp"
#include <RcppEigen.h>

// [[Rcpp::depends(RcppEigen)]]

// [[Rcpp::export]]
void demo_type_eigen_double(const std::string &type_name, std::size_t nrows,
                            std::size_t ncols) {
    demo_eigen_type<double>("double", static_cast<std::size_t>(nrows),
                            static_cast<std::size_t>(ncols));
}

// [[Rcpp::export]]
void demo_type_eigen_int(const std::string &type_name, std::size_t nrows,
                         std::size_t ncols) {
    demo_eigen_type<int>("int", static_cast<std::size_t>(nrows),
                         static_cast<std::size_t>(ncols));
}

// [[Rcpp::export]]
void demo_type_eigen_float(const std::string &type_name, std::size_t nrows,
                           std::size_t ncols) {
    demo_eigen_type<float>("float", static_cast<std::size_t>(nrows),
                           static_cast<std::size_t>(ncols));
}

// [[Rcpp::export]]
void demo_type_eigen_short(const std::string &type_name, std::size_t nrows,
                           std::size_t ncols) {
    demo_eigen_type<short>("short", static_cast<std::size_t>(nrows),
                           static_cast<std::size_t>(ncols));
}

// [[Rcpp::export]]
void demo_type_eigen_char(const std::string &type_name, std::size_t nrows,
                          std::size_t ncols) {
    demo_eigen_type<char>("char", static_cast<std::size_t>(nrows),
                          static_cast<std::size_t>(ncols));
}

// [[Rcpp::export]]
void demo_type_eigen_cfloat(const std::string &type_name, std::size_t nrows,
                            std::size_t ncols) {
    demo_eigen_type<std::complex<float>>("complex",
                                         static_cast<std::size_t>(nrows),
                                         static_cast<std::size_t>(ncols));
}

// [[Rcpp::export]]
void demo_type_eigen_cdouble(const std::string &type_name, std::size_t nrows,
                             std::size_t ncols) {
    demo_eigen_type<std::complex<double>>("complex",
                                          static_cast<std::size_t>(nrows),
                                          static_cast<std::size_t>(ncols));
}
