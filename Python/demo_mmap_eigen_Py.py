import sys

sys.path.insert(0, "build")

import pybind_wrapper_eigen as wrap_eigen


def run_eigen_demo(type_name="double", nrows=10000, ncols=10000):
    """
    Run Eigen memory-mapped matrix demo for specified type.

    Args:
        type_name: One of 'double', 'int', 'float', 'short', 'char', 'cfloat', 'cdouble'
        nrows: Number of rows
        ncols: Number of columns
    """
    type_map = {
        "double": wrap_eigen.demo_type_eigen_double,
        "int": wrap_eigen.demo_type_eigen_int,
        "float": wrap_eigen.demo_type_eigen_float,
        "short": wrap_eigen.demo_type_eigen_short,
        "char": wrap_eigen.demo_type_eigen_char,
        "cfloat": wrap_eigen.demo_type_eigen_cfloat,
        "cdouble": wrap_eigen.demo_type_eigen_cdouble,
    }

    if type_name not in type_map:
        raise ValueError(
            f"Unknown type: {type_name}. Choose from {list(type_map.keys())}"
        )

    type_map[type_name](type_name, nrows, ncols)


if __name__ == "__main__":
    # Run all types
    for dtype in ["double", "int", "float", "short", "char", "cfloat", "cdouble"]:
        print(f"\n{'='*60}")
        print(f"Running Eigen demo for type: {dtype}")
        print(f"{'='*60}")
        run_eigen_demo(dtype, nrows=10000, ncols=10000)
