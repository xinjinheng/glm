# GLM Exception Handling and Diagnostics Module

This module adds comprehensive exception handling and diagnostics capabilities to the GLM library, enhancing its stability and debuggability in real-world applications.

## Features

### 1. Exception Handling Module
- **Exception Types**: Supports various exception types including null pointer, overflow, underflow, division by zero, invalid argument, out of bounds, and illegal memory access.
- **Custom Callbacks**: Allows users to register custom exception callback functions for centralized error handling.
- **Exception Context**: Provides detailed context information including function name, file name, line number, operation type, and timestamp.
- **Conditional Compilation**: Can be enabled/disabled using the `GLM_ENABLE_EXCEPTIONS` macro.

### 2. Timeout Handling
- **Network and IO Timeouts**: Supports timeout handling for external resource interactions.
- **Configurable Timeouts**: Allows setting timeout durations, retry limits, and retry delays.
- **Retry Strategies**: Implements configurable retry logic for failed operations.
- **Timeout Result Tracking**: Returns detailed timeout results including success, timeout, failure, and retry limit reached.

### 3. Logging System
- **Log Levels**: Supports DEBUG, INFO, WARN, ERROR, and FATAL log levels.
- **Output Targets**: Logs can be directed to console, file, or both.
- **Log Rotation**: Automatically rotates log files when they reach a specified size.
- **Contextual Information**: Logs include detailed context such as timestamp, log level, file name, and line number.
- **Custom Formatting**: Supports custom log formatters.

### 4. Diagnostic Tools
- **Metric Types**: Supports counter, gauge, and timer metrics.
- **Real-time Monitoring**: Monitors key performance indicators in real-time.
- **Diagnostic Reports**: Generates structured diagnostic reports with metric summaries.
- **Custom Monitors**: Allows users to register custom diagnostic monitors for proactive issue detection.
- **Performance Analysis**: Tracks operation times and resource usage.

## Installation

### Prerequisites
- C++11 or later
- CMake 3.6 or later

### Building

1. Enable the exception handling module by setting `GLM_ENABLE_EXCEPTIONS` to 1 in `glm/detail/setup.hpp`:
   ```cpp
   #define GLM_ENABLE_EXCEPTIONS 1
   ```

2. Build the GLM library with CMake:
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

3. Link against the `glm` library in your project.

## Usage Examples

### Exception Handling

```cpp
#include <glm/glm.hpp>
#include <iostream>

void custom_exception_callback(const glm::exception& e, const glm::exception_context& context)
{
    std::cerr << "Exception: " << e.what() << " in " << context.function_name << " at " << context.file_name << ":" << context.line_number << std::endl;
}

int main()
{
    // Set custom exception callback
    glm::set_exception_callback(custom_exception_callback);
    
    try
    {
        // This will throw an invalid_argument_exception
        glm::vec3 zero_vec(0.0f, 0.0f, 0.0f);
        glm::vec3 normalized = glm::normalize(zero_vec);
    }
    catch (const glm::exception& e)
    {
        std::cerr << "Caught exception: " << e.what() << std::endl;
    }
    
    return 0;
}
```

### Timeout Handling

```cpp
#include <glm/glm.hpp>
#include <iostream>
#include <thread>

bool long_running_operation()
{
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));
    return true;
}

int main()
{
    glm::timeout_config config;
    config.timeout_duration = std::chrono::milliseconds(2000);
    config.max_retries = 2;
    config.retry_delay = std::chrono::milliseconds(500);
    
    glm::timeout_result result = glm::timeout_util::execute_with_timeout(config, long_running_operation);
    
    switch (result)
    {
        case glm::timeout_result::success:
            std::cout << "Operation succeeded\n";
            break;
        case glm::timeout_result::timeout:
            std::cout << "Operation timed out\n";
            break;
        case glm::timeout_result::retry_limit:
            std::cout << "Retry limit reached\n";
            break;
        default:
            std::cout << "Operation failed\n";
            break;
    }
    
    return 0;
}
```

### Logging

```cpp
#include <glm/glm.hpp>
#include <iostream>

int main()
{
    // Configure logging
    glm::log_config log_config;
    log_config.level = glm::log_level::info;
    log_config.output_target = glm::log_output::both;
    log_config.log_file = "application.log";
    
    // Initialize logging
    glm::log_system::get_instance().initialize(log_config);
    
    // Log messages
    GLM_LOG_INFO("Application started");
    GLM_LOG_WARN("Low memory warning");
    GLM_LOG_ERROR("Critical error occurred");
    
    // Shutdown logging
    glm::log_system::get_instance().shutdown();
    
    return 0;
}
```

### Diagnostics

```cpp
#include <glm/glm.hpp>
#include <iostream>

int main()
{
    // Initialize diagnostic system
    glm::diagnostic_system::get_instance().initialize();
    
    // Register metrics
    GLM_REGISTER_COUNTER_METRIC("matrix_multiplications");
    GLM_REGISTER_TIMER_METRIC("vector_normalizations");
    
    // Perform operations
    for (int i = 0; i < 1000; i++)
    {
        GLM_START_TIMER("vector_normalizations");
        
        glm::vec3 v = glm::vec3(1.0f, 2.0f, 3.0f);
        glm::vec3 normalized = glm::normalize(v);
        
        GLM_STOP_TIMER("vector_normalizations");
        GLM_INCREMENT_COUNTER("matrix_multiplications");
    }
    
    // Generate diagnostic report
    std::string report = glm::diagnostic_system::get_instance().generate_report();
    std::cout << "Diagnostic Report:\n" << report << std::endl;
    
    // Shutdown diagnostic system
    glm::diagnostic_system::get_instance().shutdown();
    
    return 0;
}
```

## Configuration

### Exception Handling

- `GLM_ENABLE_EXCEPTIONS`: Set to 1 to enable exception handling, 0 to disable (default: 1).

### Logging

- `log_level`: Minimum log level to output (default: INFO).
- `output_target`: Where to send log messages (console, file, or both) (default: console).
- `log_file`: Path to log file (default: "glm.log").
- `max_file_size`: Maximum size of log file before rotation (default: 1MB).
- `max_backup_files`: Maximum number of backup log files to keep (default: 5).
- `format`: Log format (detailed or simple) (default: detailed).

### Timeout

- `timeout_duration`: Maximum time to wait for an operation (default: 5 seconds).
- `max_retries`: Maximum number of retries for failed operations (default: 3).
- `retry_delay`: Delay between retries (default: 1 second).
- `enable_timeout`: Enable/disable timeout functionality (default: true).
- `enable_retries`: Enable/disable retry functionality (default: true).

## Performance Considerations

- Exception handling is disabled by default in release builds to minimize performance impact.
- Logging at DEBUG level can impact performance; use INFO or higher in release builds.
- Diagnostic metrics have minimal overhead but should be used judiciously in performance-critical code.
- Timeout handling adds thread creation overhead; avoid using it for very short operations.

## Testing

The module includes a comprehensive test suite with over 20 test cases covering:
- Null pointer exceptions
- Numerical overflow and underflow
- Division by zero
- Invalid arguments
- Out of bounds access
- Illegal memory access
- Timeout handling with various configurations
- Custom exception callbacks
- Logging system functionality
- Diagnostic tools

To run the tests:

```bash
cd build
make test
```

## Contributing

Contributions to the exception handling and diagnostics module are welcome. Please follow the existing coding style and submit pull requests with test cases.

## License

This module is part of the GLM library and is released under the MIT license.