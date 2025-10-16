#include "memory_mapped_arma_matrix.hpp"
#include "mmap_utils_arma.hpp"
#include <RcppArmadillo.h>

// [[Rcpp::depends(RcppArmadillo)]]

// [[Rcpp::export]]
void demo_type_arma_double(const std::string &type_name, std::size_t nrows,
                           std::size_t ncols) {
    demo_type_arma<double>("double", static_cast<std::size_t>(nrows),
                           static_cast<std::size_t>(ncols));
}

// [[Rcpp::export]]
void demo_type_arma_int(const std::string &type_name, std::size_t nrows,
                        std::size_t ncols) {
    demo_type_arma<int>("int", static_cast<std::size_t>(nrows),
                        static_cast<std::size_t>(ncols));
}

// [[Rcpp::export]]
void demo_type_arma_float(const std::string &type_name, std::size_t nrows,
                          std::size_t ncols) {
    demo_type_arma<float>("float", static_cast<std::size_t>(nrows),
                          static_cast<std::size_t>(ncols));
}

// [[Rcpp::export]]
void demo_type_arma_short(const std::string &type_name, std::size_t nrows,
                          std::size_t ncols) {
    demo_type_arma<short>("short", static_cast<std::size_t>(nrows),
                          static_cast<std::size_t>(ncols));
}

// [[Rcpp::export]]
void demo_type_arma_char(const std::string &type_name, std::size_t nrows,
                         std::size_t ncols) {
    demo_type_arma<char>("char", static_cast<std::size_t>(nrows),
                         static_cast<std::size_t>(ncols));
}

// [[Rcpp::export]]
void demo_type_arma_cfloat(const std::string &type_name, std::size_t nrows,
                           std::size_t ncols) {
    demo_type_arma<std::complex<float>>("complex",
                                        static_cast<std::size_t>(nrows),
                                        static_cast<std::size_t>(ncols));
}

// [[Rcpp::export]]
void demo_type_arma_cdouble(const std::string &type_name, std::size_t nrows,
                            std::size_t ncols) {
    demo_type_arma<std::complex<double>>("complex",
                                         static_cast<std::size_t>(nrows),
                                         static_cast<std::size_t>(ncols));
}
