# bash file to be integrated into the build script
# Add build directory to Python path temporarily
export PYTHONPATH=./build/:$PYTHONPATH

# Generate stubs
pybind11-stubgen mmap_eigen_py -o stubs

# Generate directly in build directory
pybind11-stubgen mmap_eigen_py -o build


