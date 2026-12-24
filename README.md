# Calculator

A C++17 command-line calculator that reads one expression per line and prints
the result. It supports `+`, `-`, `*`, `/`, and parentheses with standard
operator precedence.

## Build

You need CMake 3.31 or newer, a C++17 compiler, and GoogleTest for the tests.
Run these commands from the project root.

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build
```

To build without GoogleTest, use `-DBUILD_TESTING=OFF` instead.

## Run

```sh
./build/main/calculator
```

Enter an expression such as `(2 + 3) * 4` and press Enter to get `20`.
Press Ctrl+D on an empty line to exit on Linux or macOS.

## Run tests

After building with tests enabled, run the following command from the project root.

```sh
ctest --test-dir build --output-on-failure
```
