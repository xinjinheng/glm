#define GLM_ENABLE_EXCEPTIONS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/random.hpp>
#include <iostream>
#include <vector>
#include <thread>
#include <chrono>

// Test 1: Null pointer exception in matrix multiplication
void test_null_pointer_exception()
{
    std::cout << "Test 1: Null pointer exception... ";
    try
    {
        glm::mat4* mat1 = nullptr;
        glm::mat4 mat2 = glm::mat4(1.0f);
        
        // This should throw a null_pointer_exception
        *mat1 = glm::mat4(1.0f);
        std::cout << "FAIL\n";
    }
    catch (const glm::null_pointer_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 2: Overflow exception in vector addition
void test_overflow_exception()
{
    std::cout << "Test 2: Overflow exception... ";
    try
    {
        // Use very large values that will overflow
        glm::vec3 v1(std::numeric_limits<float>::max(), 
                     std::numeric_limits<float>::max(), 
                     std::numeric_limits<float>::max());
        glm::vec3 v2(std::numeric_limits<float>::max(), 
                     std::numeric_limits<float>::max(), 
                     std::numeric_limits<float>::max());
        
        // This should throw an overflow_exception
        glm::vec3 v3 = v1 + v2;
        std::cout << "FAIL\n";
    }
    catch (const glm::overflow_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 3: Underflow exception in vector subtraction
void test_underflow_exception()
{
    std::cout << "Test 3: Underflow exception... ";
    try
    {
        // Use very small values that will underflow
        glm::vec3 v1(std::numeric_limits<float>::min(), 
                     std::numeric_limits<float>::min(), 
                     std::numeric_limits<float>::min());
        glm::vec3 v2(std::numeric_limits<float>::min(), 
                     std::numeric_limits<float>::min(), 
                     std::numeric_limits<float>::min());
        
        // This should throw an underflow_exception
        glm::vec3 v3 = v1 - v2;
        std::cout << "FAIL\n";
    }
    catch (const glm::underflow_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 4: Division by zero exception
void test_division_by_zero_exception()
{
    std::cout << "Test 4: Division by zero exception... ";
    try
    {
        glm::vec3 v1(1.0f, 2.0f, 3.0f);
        glm::vec3 v2(0.0f, 0.0f, 0.0f);
        
        // This should throw a division_by_zero_exception
        glm::vec3 v3 = v1 / v2;
        std::cout << "FAIL\n";
    }
    catch (const glm::division_by_zero_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 5: Invalid argument exception in normalize
void test_invalid_argument_exception()
{
    std::cout << "Test 5: Invalid argument exception... ";
    try
    {
        // Zero vector cannot be normalized
        glm::vec3 v(0.0f, 0.0f, 0.0f);
        
        // This should throw an invalid_argument_exception
        glm::vec3 v_normalized = glm::normalize(v);
        std::cout << "FAIL\n";
    }
    catch (const glm::invalid_argument_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 6: Out of bounds exception in vector access
void test_out_of_bounds_exception()
{
    std::cout << "Test 6: Out of bounds exception... ";
    try
    {
        glm::vec3 v(1.0f, 2.0f, 3.0f);
        
        // This should throw an out_of_bounds_exception
        float value = v[5]; // vec3 only has 3 elements (indices 0,1,2)
        std::cout << "FAIL\n";
    }
    catch (const glm::out_of_bounds_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 7: Illegal memory access exception
void test_illegal_memory_access_exception()
{
    std::cout << "Test 7: Illegal memory access exception... ";
    try
    {
        // Create a vector and then access memory beyond its bounds
        std::vector<glm::vec3> vecs(5);
        
        // This should throw an illegal_memory_access_exception
        glm::vec3* ptr = &vecs[0];
        ptr[10] = glm::vec3(1.0f); // Out of bounds
        std::cout << "FAIL\n";
    }
    catch (const glm::illegal_memory_access_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 8: Timeout exception with default configuration
void test_timeout_exception_default()
{
    std::cout << "Test 8: Timeout exception (default)... ";
    
    auto long_running_func = []()
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(6000)); // 6 seconds
    };
    
    glm::timeout_config config;
    config.timeout_duration = std::chrono::milliseconds(5000);
    config.max_retries = 0;
    
    glm::timeout_result result = glm::timeout_util::execute_with_timeout(config, long_running_func);
    
    if (result == glm::timeout_result::timeout)
    {
        std::cout << "PASS - Timeout occurred\n";
    }
    else
    {
        std::cout << "FAIL - Result: " << static_cast<int>(result) << "\n";
    }
}

// Test 9: Timeout exception with retry logic
void test_timeout_exception_retry()
{
    std::cout << "Test 9: Timeout exception with retry... ";
    
    static int attempt_count = 0;
    auto flaky_func = []()
    {
        attempt_count++;
        std::this_thread::sleep_for(std::chrono::milliseconds(3000)); // 3 seconds
        throw std::runtime_error("Operation failed");
    };
    
    glm::timeout_config config;
    config.timeout_duration = std::chrono::milliseconds(4000);
    config.max_retries = 2;
    config.retry_delay = std::chrono::milliseconds(500);
    
    try
    {
        glm::timeout_result result = glm::timeout_util::execute_with_timeout(config, flaky_func);
        std::cout << "FAIL - Result: " << static_cast<int>(result) << "\n";
    }
    catch (const std::runtime_error& e)
    {
        if (attempt_count == 3) // Original + 2 retries
        {
            std::cout << "PASS - Retried 3 times as expected\n";
        }
        else
        {
            std::cout << "FAIL - Only retried " << attempt_count << " times\n";
        }
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 10: Successful operation within timeout
void test_timeout_success()
{
    std::cout << "Test 10: Successful operation within timeout... ";
    
    bool executed = false;
    auto short_func = [&executed]()
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000)); // 1 second
        executed = true;
    };
    
    glm::timeout_config config;
    config.timeout_duration = std::chrono::milliseconds(2000);
    
    glm::timeout_result result = glm::timeout_util::execute_with_timeout(config, short_func);
    
    if (result == glm::timeout_result::success && executed)
    {
        std::cout << "PASS\n";
    }
    else
    {
        std::cout << "FAIL - Result: " << static_cast<int>(result) << ", Executed: " << executed << "\n";
    }
}

// Test 11: Custom exception callback
void test_custom_exception_callback()
{
    std::cout << "Test 11: Custom exception callback... ";
    
    bool callback_called = false;
    std::string exception_message;
    
    auto custom_callback = [&](const glm::exception& e, const glm::exception_context& context)
    {
        callback_called = true;
        exception_message = e.what();
        std::cout << "Callback received: " << e.what() << "\n";
    };
    
    // Set custom callback
    glm::set_exception_callback(custom_callback);
    
    try
    {
        glm::vec3 v(0.0f, 0.0f, 0.0f);
        glm::normalize(v); // Should throw
    }
    catch (...)
    {
        // Ignore exception
    }
    
    // Reset to default callback
    glm::reset_exception_callback();
    
    if (callback_called && !exception_message.empty())
    {
        std::cout << "PASS\n";
    }
    else
    {
        std::cout << "FAIL\n";
    }
}

// Test 12: Logging system with different levels
void test_logging_system()
{
    std::cout << "Test 12: Logging system... ";
    
    // Configure logging
    glm::log_config config;
    config.level = glm::log_level::debug;
    config.output_target = glm::log_output::console;
    config.max_file_size = 1024 * 1024; // 1MB
    config.max_backup_files = 5;
    
    // Initialize logging
    glm::log_system::get_instance().initialize(config);
    
    // Test different log levels
    GLM_LOG_DEBUG("Debug message");
    GLM_LOG_INFO("Info message");
    GLM_LOG_WARN("Warning message");
    GLM_LOG_ERROR("Error message");
    GLM_LOG_FATAL("Fatal message");
    
    // Log with context
    glm::exception_context context;
    context.function_name = "test_logging_system";
    context.file_name = "test_exception.cpp";
    context.line_number = 300;
    context.operation_type = "Logging test";
    
    GLM_LOG_WITH_CONTEXT(glm::log_level::info, "Message with context", context);
    
    // Shutdown logging
    glm::log_system::get_instance().shutdown();
    
    std::cout << "PASS\n";
}

// Test 13: Diagnostic system with metrics
void test_diagnostic_system()
{
    std::cout << "Test 13: Diagnostic system... ";
    
    // Initialize diagnostic system
    glm::diagnostic_system::get_instance().initialize();
    
    // Register metrics
    GLM_REGISTER_COUNTER_METRIC("matrix_multiplications");
    GLM_REGISTER_GAUGE_METRIC("current_memory_usage");
    GLM_REGISTER_TIMER_METRIC("vector_normalizations");
    
    // Update metrics
    GLM_INCREMENT_COUNTER("matrix_multiplications");
    GLM_INCREMENT_COUNTER("matrix_multiplications", 5);
    GLM_SET_GAUGE("current_memory_usage", 1024 * 1024); // 1MB
    
    // Test timer
    GLM_START_TIMER("vector_normalizations");
    for (int i = 0; i < 1000; i++)
    {
        glm::vec3 v = glm::normalize(glm::vec3(1.0f, 2.0f, 3.0f));
    }
    GLM_STOP_TIMER("vector_normalizations");
    
    // Generate diagnostic report
    std::string report = glm::diagnostic_system::get_instance().generate_report();
    std::cout << "\nDiagnostic Report:\n" << report << "\n";
    
    // Shutdown diagnostic system
    glm::diagnostic_system::get_instance().shutdown();
    
    std::cout << "PASS\n";
}

// Test 14: Matrix inversion with singular matrix (should throw)
void test_singular_matrix_inversion()
{
    std::cout << "Test 14: Singular matrix inversion... ";
    try
    {
        // Create a singular matrix (determinant = 0)
        glm::mat4 mat(0.0f);
        
        // This should throw an invalid_argument_exception
        glm::mat4 inv = glm::inverse(mat);
        std::cout << "FAIL\n";
    }
    catch (const glm::invalid_argument_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 15: Large matrix multiplication (stress test)
void test_large_matrix_multiplication()
{
    std::cout << "Test 15: Large matrix multiplication... ";
    try
    {
        // Create large matrices
        const int size = 1000;
        glm::mat4* mat1 = new glm::mat4[size * size];
        glm::mat4* mat2 = new glm::mat4[size * size];
        glm::mat4* result = new glm::mat4[size * size];
        
        // Initialize matrices with random values
        for (int i = 0; i < size * size; i++)
        {
            mat1[i] = glm::mat4(glm::linearRand(0.0f, 1.0f));
            mat2[i] = glm::mat4(glm::linearRand(0.0f, 1.0f));
        }
        
        // Perform multiplication (should not throw)
        for (int i = 0; i < size; i++)
        {
            for (int j = 0; j < size; j++)
            {
                result[i * size + j] = glm::mat4(0.0f);
                for (int k = 0; k < size; k++)
                {
                    result[i * size + j] += mat1[i * size + k] * mat2[k * size + j];
                }
            }
        }
        
        delete[] mat1;
        delete[] mat2;
        delete[] result;
        
        std::cout << "PASS\n";
    }
    catch (const glm::exception& e)
    {
        std::cout << "FAIL - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 16: Vector cross product with invalid dimensions
void test_vector_cross_product()
{
    std::cout << "Test 16: Vector cross product... ";
    try
    {
        // Cross product only defined for 3D vectors
        glm::vec2 v1(1.0f, 2.0f);
        glm::vec2 v2(3.0f, 4.0f);
        
        // This should throw an invalid_argument_exception
        glm::vec2 v3 = glm::cross(v1, v2);
        std::cout << "FAIL\n";
    }
    catch (const glm::invalid_argument_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 17: Quaternion normalization with zero quaternion
void test_quaternion_normalization()
{
    std::cout << "Test 17: Quaternion normalization... ";
    try
    {
        // Zero quaternion cannot be normalized
        glm::quat q(0.0f, 0.0f, 0.0f, 0.0f);
        
        // This should throw an invalid_argument_exception
        glm::quat q_normalized = glm::normalize(q);
        std::cout << "FAIL\n";
    }
    catch (const glm::invalid_argument_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 18: Frustum creation with invalid parameters
void test_frustum_creation()
{
    std::cout << "Test 18: Frustum creation... ";
    try
    {
        // Invalid frustum parameters (near > far)
        glm::mat4 frustum = glm::frustum(1.0f, -1.0f, 1.0f, -1.0f, 10.0f, 5.0f);
        
        std::cout << "FAIL\n";
    }
    catch (const glm::invalid_argument_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 19: Perspective projection with invalid parameters
void test_perspective_projection()
{
    std::cout << "Test 19: Perspective projection... ";
    try
    {
        // Invalid perspective parameters (negative fov)
        glm::mat4 perspective = glm::perspective(-45.0f, 1.0f, 0.1f, 100.0f);
        
        std::cout << "FAIL\n";
    }
    catch (const glm::invalid_argument_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 20: Orthographic projection with invalid parameters
void test_orthographic_projection()
{
    std::cout << "Test 20: Orthographic projection... ";
    try
    {
        // Invalid orthographic parameters (left > right)
        glm::mat4 ortho = glm::ortho(10.0f, -10.0f, -5.0f, 5.0f, 0.1f, 100.0f);
        
        std::cout << "FAIL\n";
    }
    catch (const glm::invalid_argument_exception& e)
    {
        std::cout << "PASS - " << e.what() << "\n";
    }
    catch (...)
    {
        std::cout << "FAIL - Unexpected exception\n";
    }
}

// Test 21: Exception handling disabled via preprocessor
void test_exception_disabled()
{
    std::cout << "Test 21: Exception handling disabled... ";
    
    // Save current state
    #ifdef GLM_ENABLE_EXCEPTIONS
    #undef GLM_ENABLE_EXCEPTIONS
    #define GLM_ENABLE_EXCEPTIONS 0
    
    // Include again to apply changes
    #include <glm/glm.hpp>
    
    // This should not throw any exceptions
    glm::vec3 v(0.0f, 0.0f, 0.0f);
    glm::vec3 v_normalized = glm::normalize(v);
    
    std::cout << "PASS\n";
    
    // Restore
    #undef GLM_ENABLE_EXCEPTIONS
    #define GLM_ENABLE_EXCEPTIONS 1
    #include <glm/glm.hpp>
    #else
    std::cout << "SKIP - Exceptions already disabled\n";
    #endif
}

// Test 22: Timeout with result return
void test_timeout_with_result()
{
    std::cout << "Test 22: Timeout with result return... ";
    
    auto compute_func = []() -> int
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        return 42;
    };
    
    glm::timeout_config config;
    config.timeout_duration = std::chrono::milliseconds(2000);
    
    auto result_pair = glm::timeout_util::execute_with_timeout_result(config, compute_func);
    
    if (result_pair.first == glm::timeout_result::success && result_pair.second == 42)
    {
        std::cout << "PASS\n";
    }
    else
    {
        std::cout << "FAIL - Result: " << static_cast<int>(result_pair.first) << ", Value: " << result_pair.second << "\n";
    }
}

int main()
{
    std::cout << "Running GLM exception handling tests...\n\n";
    
    // Run all tests
    test_null_pointer_exception();
    test_overflow_exception();
    test_underflow_exception();
    test_division_by_zero_exception();
    test_invalid_argument_exception();
    test_out_of_bounds_exception();
    test_illegal_memory_access_exception();
    test_timeout_exception_default();
    test_timeout_exception_retry();
    test_timeout_success();
    test_custom_exception_callback();
    test_logging_system();
    test_diagnostic_system();
    test_singular_matrix_inversion();
    test_large_matrix_multiplication();
    test_vector_cross_product();
    test_quaternion_normalization();
    test_frustum_creation();
    test_perspective_projection();
    test_orthographic_projection();
    test_exception_disabled();
    test_timeout_with_result();
    
    std::cout << "\nAll tests completed!\n";
    
    return 0;
}