# GLM Exception Handling and Diagnostics Module Installation Guide

This guide will walk you through the process of installing and building the GLM Exception Handling and Diagnostics Module.

## Prerequisites

### 1. C++ Compiler
You need a C++ compiler that supports C++11 or later. Here are some options:
- **Microsoft Visual Studio** (recommended for Windows)
- **GCC** (for Linux/macOS)
- **Clang** (for Linux/macOS)

### 2. CMake
CMake is required to build the project. You can download it from the official website:
- **Download**: https://cmake.org/download/
- **Installation Guide**: Follow the instructions for your operating system

## Installation Steps

### 1. Download or Clone the GLM Library

If you don't already have GLM, you can download it from the official repository:
```bash
git clone https://github.com/g-truc/glm.git
cd glm
```

### 2. Enable the Exception Handling Module

The exception handling module is disabled by default. To enable it, edit the file `glm/detail/setup.hpp` and set `GLM_ENABLE_EXCEPTIONS` to 1:

```cpp
// In glm/detail/setup.hpp
#define GLM_ENABLE_EXCEPTIONS 1
```

### 3. Build the Library

#### Windows (Visual Studio)

1. Open **CMake GUI**
2. Set the "Where is the source code" field to the path of the GLM library
3. Set the "Where to build the binaries" field to a build directory (e.g., `build`)
4. Click **Configure**
5. Select your Visual Studio version from the dropdown menu
6. Click **Finish**
7. Wait for the configuration to complete
8. Click **Generate**
9. Open the generated solution file (`glm.sln`) in Visual Studio
10. Build the solution (Ctrl+Shift+B)

#### Linux/macOS

1. Open a terminal
2. Navigate to the GLM library directory
3. Create a build directory:
   ```bash
   mkdir build
   cd build
   ```
4. Run CMake:
   ```bash
   cmake .. -DGLM_BUILD_LIBRARY=ON -DGLM_BUILD_TESTS=ON
   ```
5. Build the project:
   ```bash
   make
   ```

### 4. Run the Tests

To verify that the exception handling module is working correctly, run the tests:

#### Windows (Visual Studio)
1. In Visual Studio, set the `test_exception` project as the startup project
2. Run the project (F5)

#### Linux/macOS
```bash
./test_exception
```

### 5. Build the Example

The example application demonstrates how to use the exception handling and diagnostics features:

#### Windows (Visual Studio)
1. Set the `example_exception` project as the startup project
2. Run the project (F5)

#### Linux/macOS
```bash
./example_exception
```

## Configuration Options

You can customize the build using the following CMake options:

| Option | Description | Default |
|--------|-------------|---------|
| `GLM_BUILD_LIBRARY` | Build the GLM library as a static or shared library | `ON` |
| `GLM_BUILD_TESTS` | Build the test suite | `ON` |
| `GLM_ENABLE_EXCEPTIONS` | Enable exception handling and diagnostics | `ON` |
| `GLM_ENABLE_CXX_17` | Enable C++17 features | `OFF` |
| `GLM_ENABLE_CXX_20` | Enable C++20 features | `OFF` |
| `GLM_ENABLE_SIMD_SSE2` | Enable SSE2 optimizations | `OFF` |
| `GLM_ENABLE_SIMD_AVX` | Enable AVX optimizations | `OFF` |
| `GLM_ENABLE_FAST_MATH` | Enable fast math optimizations | `OFF` |

## Troubleshooting

### CMake is not found
- Make sure CMake is installed and added to your system PATH
- On Windows, you may need to restart your terminal or IDE after installing CMake

### Build errors
- Make sure you're using a C++ compiler that supports C++11 or later
- Check that all dependencies are installed correctly
- Try cleaning the build directory and rebuilding

### Tests fail
- Make sure the exception handling module is enabled (`GLM_ENABLE_EXCEPTIONS=1`)
- Check the test output for detailed error messages
- Verify that your system meets the minimum requirements

## Integration with Your Project

To use the GLM Exception Handling and Diagnostics Module in your project:

### 1. Include the GLM Headers

```cpp
#include <glm/glm.hpp>
```

### 2. Link Against the GLM Library

- **Windows**: Link against `glm.lib` (release) or `glm-d.lib` (debug)
- **Linux/macOS**: Link against `libglm.a` (static) or `libglm.so`/`libglm.dylib` (shared)

### 3. Enable Exception Handling

Make sure `GLM_ENABLE_EXCEPTIONS` is defined as 1 in your project:

```cpp
#define GLM_ENABLE_EXCEPTIONS 1
#include <glm/glm.hpp>
```

Or add it as a compiler flag:
- **Visual Studio**: `/DGLM_ENABLE_EXCEPTIONS=1`
- **GCC/Clang**: `-DGLM_ENABLE_EXCEPTIONS=1`

## Example Usage

Here's a simple example that demonstrates the exception handling feature:

```cpp
#include <glm/glm.hpp>
#include <iostream>

int main()
{
    try
    {
        // This will throw an invalid_argument_exception
        glm::vec3 zero_vec(0.0f, 0.0f, 0.0f);
        glm::vec3 normalized = glm::normalize(zero_vec);
    }
    catch (const glm::invalid_argument_exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
        std::cerr << "Function: " << e.context().function_name << std::endl;
        std::cerr << "File: " << e.context().file_name << ":" << e.context().line_number << std::endl;
    }
    
    return 0;
}
```

## Additional Resources

- **GLM Official Website**: https://glm.g-truc.net/
- **GLM Documentation**: https://glm.g-truc.net/0.9.9/api/index.html
- **CMake Documentation**: https://cmake.org/documentation/

## Support

If you encounter any issues or have questions, please refer to the GLM community resources:
- **GitHub Issues**: https://github.com/g-truc/glm/issues
- **Forum**: https://discourse.glm.g-truc.net/

## License

The GLM Exception Handling and Diagnostics Module is released under the MIT license, the same as the GLM library itself.