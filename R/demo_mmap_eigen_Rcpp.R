library(Rcpp)

# Compile and load C++ function to R session
Rcpp::sourceCpp("src/rcpp_wrapper_eigen.cpp")


run_eigen_demo <- function(
    type = c("double", "int", "float", "short", "char", "cfloat", "cdouble"),
    nrows = 10000,
    ncols = 10000) {
  type <- match.arg(type)
  switch(type,
    double  = demo_type_eigen_double(type, nrows, ncols),
    int     = demo_type_eigen_int(type, nrows, ncols),
    float   = demo_type_eigen_float(type, nrows, ncols),
    short   = demo_type_eigen_short(type, nrows, ncols),
    char    = demo_type_eigen_char(type, nrows, ncols),
    cfloat  = demo_type_eigen_cfloat(type, nrows, ncols),
    cdouble = demo_type_eigen_cdouble(type, nrows, ncols)
  )
}

nores <- sapply(
  c("double", "int", "float", "short", "char", "cfloat", "cdouble"),
  function(x) {
    run_eigen_demo(x)
  }
)
