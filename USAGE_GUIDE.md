# GLM Exception Handling and Diagnostics Usage Guide

This guide provides a quick start for using the new exception handling and diagnostics features in GLM.

## Table of Contents

1. [Enabling Exception Handling](#enabling-exception-handling)
2. [Basic Exception Handling](#basic-exception-handling)
3. [Using Custom Exception Callbacks](#using-custom-exception-callbacks)
4. [Timeout Handling](#timeout-handling)
5. [Logging](#logging)
6. [Diagnostic Tools](#diagnostic-tools)
7. [Best Practices](#best-practices)

## 1. Enabling Exception Handling

To enable the exception handling and diagnostics features, you need to define `GLM_ENABLE_EXCEPTIONS` before including GLM headers:

```cpp
#define GLM_ENABLE_EXCEPTIONS 1
#include <glm/glm.hpp>
```

Alternatively, you can set this flag in your build system (e.g., CMake, Visual Studio).

## 2. Basic Exception Handling

GLM now throws exceptions for various error conditions. Here's how to catch and handle them:

```cpp
#include <glm/glm.hpp>
#include <iostream>

int main()
{
    try
    {
        // This will throw a division_by_zero_exception
        glm::vec3 v(1.0f, 0.0f, 0.0f);
        glm::vec3 result = glm::normalize(v / 0.0f);
    }
    catch (const glm::division_by_zero_exception& e)
    {
        std::cerr << "Division by zero: " << e.what() << std::endl;
        std::cerr << "Function: " << e.context().function_name << std::endl;
        std::cerr << "File: " << e.context().file_name << ":" << e.context().line_number << std::endl;
    }
    catch (const glm::exception& e)
    {
        std::cerr << "GLM exception: " << e.what() << std::endl;
        std::cerr << "Type: " << static_cast<int>(e.type()) << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Standard exception: " << e.what() << std::endl;
    }
    
    return 0;
}
```

## 3. Using Custom Exception Callbacks

You can set a custom exception callback to handle exceptions globally:

```cpp
#include <glm/glm.hpp>
#include <iostream>

void custom_exception_callback(const glm::exception& e, const glm::exception_context& context)
{
    std::cerr << "Custom exception handler:" << std::endl;
    std::cerr << "Message: " << e.what() << std::endl;
    std::cerr << "Type: " << static_cast<int>(e.type()) << std::endl;
    std::cerr << "Function: " << context.function_name << std::endl;
    std::cerr << "File: " << context.file_name << ":" << context.line_number << std::endl;
    
    // You could also log the exception to a file or send it to a monitoring system
}

int main()
{
    // Set the custom exception callback
    glm::set_exception_callback(custom_exception_callback);
    
    try
    {
        // This will trigger the custom exception callback
        glm::mat4 m;
        glm::mat4 inverse = glm::inverse(m); // Singular matrix
    }
    catch (const glm::exception& e)
    {
        // The exception is still thrown after the callback is executed
        std::cerr << "Exception caught in main: " << e.what() << std::endl;
    }
    
    return 0;
}
```

## 4. Timeout Handling

GLM provides timeout utilities for operations that might take too long:

```cpp
#include <glm/glm.hpp>
#include <iostream>
#include <thread>

// Simulate a long-running operation
void long_running_operation()
{
    std::this_thread::sleep_for(std::chrono::seconds(10));
}

int main()
{
    glm::timeout_config config;
    config.timeout_duration = std::chrono::seconds(5); // 5 second timeout
    config.max_retries = 2; // Retry up to 2 times
    config.retry_delay = std::chrono::milliseconds(500); // 500ms delay between retries
    
    glm::timeout_result result = glm::timeout_util::execute_with_timeout(config, long_running_operation);
    
    switch (result)
    {
        case glm::timeout_result::success:
            std::cout << "Operation completed successfully" << std::endl;
            break;
        case glm::timeout_result::timeout:
            std::cout << "Operation timed out" << std::endl;
            break;
        case glm::timeout_result::failed:
            std::cout << "Operation failed" << std::endl;
            break;
        case glm::timeout_result::retry_limit:
            std::cout << "Retry limit reached" << std::endl;
            break;
    }
    
    return 0;
}
```

## 5. Logging

GLM's logging system allows you to log messages with different levels:

```cpp
#include <glm/glm.hpp>

int main()
{
    // Initialize logging system
    glm::log_config log_config;
    log_config.level = glm::log_level::debug; // Log all messages from debug level and above
    log_config.output_target = glm::log_output::both; // Log to both console and file
    log_config.log_file = "glm_app.log"; // Log file name
    
    glm::log_system::get_instance().initialize(log_config);
    
    // Log messages
    GLM_LOG_DEBUG("Debug message");
    GLM_LOG_INFO("Info message");
    GLM_LOG_WARN("Warning message");
    GLM_LOG_ERROR("Error message");
    GLM_LOG_FATAL("Fatal error message");
    
    // Log with context
    glm::exception_context context;
    context.function_name = "main";
    context.file_name = __FILE__;
    context.line_number = __LINE__;
    context.add_info("operation", "matrix_inversion");
    
    GLM_LOG_WITH_CONTEXT(glm::log_level::error, "Matrix inversion failed", context);
    
    // Shutdown logging system
    glm::log_system::get_instance().shutdown();
    
    return 0;
}
```

## 6. Diagnostic Tools

GLM's diagnostic tools allow you to monitor performance and error metrics:

```cpp
#include <glm/glm.hpp>
#include <iostream>

// Custom diagnostic monitor
class custom_monitor : public glm::diagnostic_monitor
{
public:
    void on_metric_updated(const std::string& metric_name, const glm::metric& metric, const std::string& context) override
    {
        std::cout << "Metric updated: " << metric_name << ": " << metric.to_string() << std::endl;
    }
    
    void on_exception_occurred(const glm::exception& e, const glm::exception_context& context) override
    {
        std::cout << "Exception occurred: " << e.what() << std::endl;
    }
    
    void on_report_generated(const std::string& report) override
    {
        std::cout << "Diagnostic report:\n" << report << std::endl;
    }
};

int main()
{
    // Initialize diagnostic system
    glm::diagnostic_system::get_instance().initialize();
    
    // Register metrics
    GLM_REGISTER_COUNTER_METRIC("matrix_inversions", "Number of matrix inversions performed");
    GLM_REGISTER_GAUGE_METRIC("current_memory_usage", "Current memory usage in bytes");
    GLM_REGISTER_TIMER_METRIC("matrix_inversion_time", "Time taken for matrix inversions");
    
    // Add custom monitor
    auto monitor = std::make_shared<custom_monitor>();
    glm::diagnostic_system::get_instance().add_monitor(monitor);
    
    // Use metrics
    GLM_START_TIMER("matrix_inversion_time");
    
    try
    {
        glm::mat4 m = glm::mat4(1.0f);
        glm::mat4 inv = glm::inverse(m);
        GLM_INCREMENT_COUNTER("matrix_inversions", 1);
    }
    catch (const glm::exception& e)
    {
        GLM_LOG_ERROR("Matrix inversion failed: " << e.what());
    }
    
    GLM_STOP_TIMER("matrix_inversion_time");
    GLM_SET_GAUGE("current_memory_usage", 1024 * 1024); // 1MB
    
    // Generate and log diagnostic report
    std::string report = glm::diagnostic_system::get_instance().generate_report();
    std::cout << "Diagnostic Report:\n" << report << std::endl;
    
    // Shutdown diagnostic system
    glm::diagnostic_system::get_instance().shutdown();
    
    return 0;
}
```

## 7. Best Practices

1. **Enable exceptions only when needed**: While exceptions are useful for debugging and robustness, they can have a small performance impact. Consider disabling them in performance-critical code paths.

2. **Use custom exception callbacks for centralized error handling**: This allows you to log exceptions consistently across your application.

3. **Use timeout handling for potentially long-running operations**: This prevents your application from hanging indefinitely.

4. **Log strategically**: Use appropriate log levels (DEBUG for development, INFO for normal operation, WARN/ERROR for issues). Avoid excessive logging in performance-critical code.

5. **Monitor key metrics**: Track metrics that are important for your application's performance and stability (e.g., matrix inversion time, memory usage).

6. **Clean up resources**: Make sure to shutdown the logging and diagnostic systems when they're no longer needed.

7. **Handle exceptions gracefully**: Don't just catch exceptions and ignore them. Take appropriate action (e.g., log the error, notify the user, retry the operation).

8. **Use context information**: The exception context provides valuable information about where and when an exception occurred. Use this information to diagnose issues more quickly.

## Performance Considerations

- Exception handling has a small overhead when exceptions are thrown. However, the overhead when no exceptions are thrown is negligible.
- Logging can have a performance impact if done excessively. Consider using a lower log level in production.
- Diagnostic metrics use atomic operations, which are fast but not free. Use them judiciously in performance-critical code.
- Timeout handling involves thread synchronization, which can have a small overhead.

## Conclusion

The new exception handling and diagnostics features in GLM provide powerful tools for building more robust and maintainable applications. By following this guide, you can quickly start using these features to improve the stability and debuggability of your GLM-based code.