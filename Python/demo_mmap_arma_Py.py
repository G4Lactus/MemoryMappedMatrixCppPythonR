import sys

sys.path.insert(0, "build")

import pybind_wrapper_arma as wrap_arma


def run_arma_demo(type_name="double", nrows=10000, ncols=10000):
    """
    Run Eigen memory-mapped matrix demo for specified type.

    Args:
        type_name: One of 'double', 'int', 'float', 'short', 'char', 'cfloat', 'cdouble'
        nrows: Number of rows
        ncols: Number of columns
    """
    type_map = {
        "double": wrap_arma.demo_type_arma_double,
        "int": wrap_arma.demo_type_arma_int,
        "float": wrap_arma.demo_type_arma_float,
        "short": wrap_arma.demo_type_arma_short,
        "char": wrap_arma.demo_type_arma_char,
        "cfloat": wrap_arma.demo_type_arma_cfloat,
        "cdouble": wrap_arma.demo_type_arma_cdouble,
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
        run_arma_demo(dtype, nrows=10000, ncols=10000)
