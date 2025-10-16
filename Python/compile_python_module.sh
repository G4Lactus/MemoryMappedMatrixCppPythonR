#!/bin/bash

set -e

# Get the directory where this script is located
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

# Go to project root (parent of Python/)
PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

cd "$PROJECT_ROOT"

# Ensure conda environment is activated
if [ -z "$CONDA_PREFIX" ]; then
    echo "Error: Conda environment not activated!"
    exit 1
fi

# Clean and build
rm -f build/CMakeCache.txt
rm -rf build/CMakeFiles

# Set CMAKE_PREFIX_PATH to conda environment
CMAKE_PREFIX_PATH=$CONDA_PREFIX cmake -S src -B build
cmake --build build

# Generate type stubs
echo "Generating type stubs ."
for MODULE in pybind_wrapper_eigen pybind_wrapper_arma; do
    if [ -f /build/${MODULE}$(python3-config --extension-suffix) ]; then
        PYTHONPATH=./build pybind11-stubgen "$MODULE" -o ./build || echo "Stubgen warning for $MODULE"
    fi
done

# Generate py.typed marker
touch build/py.typed

echo "Build complete! Module and stubs in dir ./build/"
