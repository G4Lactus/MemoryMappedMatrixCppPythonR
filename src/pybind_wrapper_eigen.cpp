#include "mmap_utils_eigen.hpp"
#include <complex>
#include <pybind11/pybind11.h>

namespace py = pybind11;

// EIGEN DEMO WRAPPERS
void demo_type_eigen_double(std::string type_name, std::size_t nrows,
                            std::size_t ncols) {
    demo_eigen_type<double>(type_name, nrows, ncols);
}
void demo_type_eigen_int(std::string type_name, std::size_t nrows,
                         std::size_t ncols) {
    demo_eigen_type<int>(type_name, nrows, ncols);
}
void demo_type_eigen_float(std::string type_name, std::size_t nrows,
                           std::size_t ncols) {
    demo_eigen_type<float>(type_name, nrows, ncols);
}
void demo_type_eigen_short(std::string type_name, std::size_t nrows,
                           std::size_t ncols) {
    demo_eigen_type<short>(type_name, nrows, ncols);
}
void demo_type_eigen_char(std::string type_name, std::size_t nrows,
                          std::size_t ncols) {
    demo_eigen_type<char>(type_name, nrows, ncols);
}
void demo_type_eigen_cfloat(std::string type_name, std::size_t nrows,
                            std::size_t ncols) {
    demo_eigen_type<std::complex<float>>(type_name, nrows, ncols);
}
void demo_type_eigen_cdouble(std::string type_name, std::size_t nrows,
                             std::size_t ncols) {
    demo_eigen_type<std::complex<double>>(type_name, nrows, ncols);
}

PYBIND11_MODULE(pybind_wrapper_eigen, m) {
    m.def("demo_type_eigen_double", &demo_type_eigen_double);
    m.def("demo_type_eigen_int", &demo_type_eigen_int);
    m.def("demo_type_eigen_float", &demo_type_eigen_float);
    m.def("demo_type_eigen_short", &demo_type_eigen_short);
    m.def("demo_type_eigen_char", &demo_type_eigen_char);
    m.def("demo_type_eigen_cfloat", &demo_type_eigen_cfloat);
    m.def("demo_type_eigen_cdouble", &demo_type_eigen_cdouble);
}
