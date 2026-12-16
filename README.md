# VeloCSV

High-performance, multi-threaded CSV & telemetry parsing engine written in C++17 using zero-copy POSIX `mmap` I/O and `pybind11` NumPy bindings for Python.

## Build (macOS / Linux)
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/velocsv_cli sample.csv