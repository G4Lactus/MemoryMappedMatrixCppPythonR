#include "mmap_utils_arma.hpp"
#include <complex>
#include <pybind11/pybind11.h>

namespace py = pybind11;

// ARMA DEMO WRAPPERS
void demo_type_arma_double(std::string type_name, std::size_t nrows,
                           std::size_t ncols) {
    demo_type_arma<double>(type_name, nrows, ncols);
}
void demo_type_arma_int(std::string type_name, std::size_t nrows,
                        std::size_t ncols) {
    demo_type_arma<int>(type_name, nrows, ncols);
}
void demo_type_arma_float(std::string type_name, std::size_t nrows,
                          std::size_t ncols) {
    demo_type_arma<float>(type_name, nrows, ncols);
}
void demo_type_arma_short(std::string type_name, std::size_t nrows,
                          std::size_t ncols) {
    demo_type_arma<short>(type_name, nrows, ncols);
}
void demo_type_arma_char(std::string type_name, std::size_t nrows,
                         std::size_t ncols) {
    demo_type_arma<char>(type_name, nrows, ncols);
}
void demo_type_arma_cfloat(std::string type_name, std::size_t nrows,
                           std::size_t ncols) {
    demo_type_arma<std::complex<float>>(type_name, nrows, ncols);
}
void demo_type_arma_cdouble(std::string type_name, std::size_t nrows,
                            std::size_t ncols) {
    demo_type_arma<std::complex<double>>(type_name, nrows, ncols);
}

PYBIND11_MODULE(pybind_wrapper_arma, m) {
    m.def("demo_type_arma_double", &demo_type_arma_double);
    m.def("demo_type_arma_int", &demo_type_arma_int);
    m.def("demo_type_arma_float", &demo_type_arma_float);
    m.def("demo_type_arma_short", &demo_type_arma_short);
    m.def("demo_type_arma_char", &demo_type_arma_char);
    m.def("demo_type_arma_cfloat", &demo_type_arma_cfloat);
    m.def("demo_type_arma_cdouble", &demo_type_arma_cdouble);
}
