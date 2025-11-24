#include <glm/glm.hpp>
#include <glm/glm_exception_config.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>

// Test configuration loading
void test_config_loading()
{
    std::cout << "=== Testing Configuration Loading ===\n";

    // Test 1: Load default configuration
    std::cout << "1. Testing default configuration...\n";
    if (glm::exception_config_manager::initialize())
    {
        std::cout << "   ✓ Default configuration loaded successfully\n";
        auto& config = GLM_EXCEPTION_CONFIG;
        std::cout << "   - Exception mode: " << (config.get_exception_mode() == glm::exception_mode::STRICT ? "Strict" : "Unknown") << "\n";
        std::cout << "   - Logging enabled: " << (config.is_logging_enabled() ? "true" : "false") << "\n";
        std::cout << "   - Diagnostics enabled: " << (config.is_diagnostics_enabled() ? "true" : "false") << "\n";
    }
    else
    {
        std::cout << "   ✗ Failed to load default configuration\n";
        return;
    }

    // Test 2: Save and load configuration
    std::cout << "\n2. Testing save and load configuration...\n";
    auto& config = GLM_EXCEPTION_CONFIG;
    config.set_exception_mode(glm::exception_mode::RELAXED);
    config.set_min_log_level(glm::log_level::DEBUG);
    config.set_default_timeout(5000);
    config.set_max_retries(5);
    
    if (config.save_to_file("test_config.ini"))
    {
        std::cout << "   ✓ Configuration saved successfully\n";
        
        // Shutdown and reinitialize with saved config
        glm::exception_config_manager::shutdown();
        
        if (glm::exception_config_manager::initialize("test_config.ini"))
        {
            std::cout << "   ✓ Configuration loaded successfully\n";
            auto& loaded_config = GLM_EXCEPTION_CONFIG;
            std::cout << "   - Exception mode: " << (loaded_config.get_exception_mode() == glm::exception_mode::RELAXED ? "Relaxed" : "Unknown") << "\n";
            std::cout << "   - Min log level: " << (loaded_config.get_min_log_level() == glm::log_level::DEBUG ? "Debug" : "Unknown") << "\n";
            std::cout << "   - Default timeout: " << loaded_config.get_default_timeout() << "\n";
            std::cout << "   - Max retries: " << loaded_config.get_max_retries() << "\n";
        }
        else
        {
            std::cout << "   ✗ Failed to load saved configuration\n";
        }
    }
    else
    {
        std::cout << "   ✗ Failed to save configuration\n";
    }

    // Test 3: Test exception enable/disable
    std::cout << "\n3. Testing exception enable/disable...\n";
    config.set_exception_enabled(glm::exception_type::SINGULAR_MATRIX, false);
    std::cout << "   - Singular matrix exception enabled: " << (config.is_exception_enabled(glm::exception_type::SINGULAR_MATRIX) ? "true" : "false") << "\n";
    
    config.set_exception_enabled(glm::exception_type::SINGULAR_MATRIX, true);
    std::cout << "   - Singular matrix exception enabled after re-enable: " << (config.is_exception_enabled(glm::exception_type::SINGULAR_MATRIX) ? "true" : "false") << "\n";

    // Test 4: Test log targets
    std::cout << "\n4. Testing log targets...\n";
    auto targets = config.get_log_targets();
    std::cout << "   - Number of log targets: " << targets.size() << "\n";
    
    // Add a file log target
    auto file_target = std::make_shared<glm::file_log_target>("test_log.log");
    config.add_log_target(file_target);
    std::cout << "   - Number of log targets after adding file: " << config.get_log_targets().size() << "\n";
    
    // Remove the file log target
    config.remove_log_target(file_target);
    std::cout << "   - Number of log targets after removing file: " << config.get_log_targets().size() << "\n";

    // Test 5: Test configuration validation
    std::cout << "\n5. Testing configuration validation...\n";
    if (config.validate())
    {
        std::cout << "   ✓ Configuration is valid\n";
    }
    else
    {
        std::cout << "   ✗ Configuration is invalid\n";
    }

    // Clean up
    std::remove("test_config.ini");
    std::remove("test_log.log");
    
    std::cout << "\n=== Configuration Loading Tests Complete ===\n\n";
}

// Test exception handling behavior based on configuration
void test_exception_behavior()
{
    std::cout << "=== Testing Exception Handling Behavior ===\n";

    // Test 1: Strict mode
    std::cout << "1. Testing Strict exception mode...\n";
    auto& config = GLM_EXCEPTION_CONFIG;
    config.set_exception_mode(glm::exception_mode::STRICT);
    config.set_exception_enabled(glm::exception_type::SINGULAR_MATRIX, true);
    
    try
    {
        glm::mat4 m = glm::mat4(0.0f); // Singular matrix
        glm::mat4 inv = glm::inverse(m);
        std::cout << "   ✗ Expected singular_matrix_exception but none was thrown\n";
    }
    catch (const glm::singular_matrix_exception& e)
    {
        std::cout << "   ✓ Correctly caught singular_matrix_exception: " << e.what() << "\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "   ✗ Caught unexpected exception type: " << e.what() << "\n";
    }

    // Test 2: Relaxed mode
    std::cout << "\n2. Testing Relaxed exception mode...\n";
    config.set_exception_mode(glm::exception_mode::RELAXED);
    
    try
    {
        glm::mat4 m = glm::mat4(0.0f); // Singular matrix
        glm::mat4 inv = glm::inverse(m);
        std::cout << "   ✓ No exception thrown in relaxed mode (expected behavior)\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "   ✗ Unexpected exception thrown in relaxed mode: " << e.what() << "\n";
    }

    // Test 3: Disabled mode
    std::cout << "\n3. Testing Disabled exception mode...\n";
    config.set_exception_mode(glm::exception_mode::DISABLED);
    
    try
    {
        glm::mat4 m = glm::mat4(0.0f); // Singular matrix
        glm::mat4 inv = glm::inverse(m);
        std::cout << "   ✓ No exception thrown in disabled mode (expected behavior)\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "   ✗ Unexpected exception thrown in disabled mode: " << e.what() << "\n";
    }

    // Test 4: Specific exception type disabled
    std::cout << "\n4. Testing specific exception type disabled...\n";
    config.set_exception_mode(glm::exception_mode::STRICT);
    config.set_exception_enabled(glm::exception_type::SINGULAR_MATRIX, false);
    
    try
    {
        glm::mat4 m = glm::mat4(0.0f); // Singular matrix
        glm::mat4 inv = glm::inverse(m);
        std::cout << "   ✓ No exception thrown when singular_matrix_exception is disabled\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "   ✗ Unexpected exception thrown when singular_matrix_exception is disabled: " << e.what() << "\n";
    }

    // Test 5: Exception callback
    std::cout << "\n5. Testing exception callback...\n";
    bool callback_called = false;
    std::string exception_message;
    
    config.set_exception_callback([&](const glm::exception& e) {
        callback_called = true;
        exception_message = e.what();
        std::cout << "   ✓ Exception callback called: " << e.what() << "\n";
    });
    
    config.set_exception_enabled(glm::exception_type::SINGULAR_MATRIX, true);
    
    try
    {
        glm::mat4 m = glm::mat4(0.0f); // Singular matrix
        glm::mat4 inv = glm::inverse(m);
    }
    catch (const std::exception& e)
    {
        // Exception should still be thrown in strict mode
    }
    
    if (callback_called)
    {
        std::cout << "   ✓ Exception callback was executed\n";
    }
    else
    {
        std::cout << "   ✗ Exception callback was not executed\n";
    }

    // Reset callback
    config.set_exception_callback(nullptr);

    std::cout << "\n=== Exception Handling Behavior Tests Complete ===\n\n";
}

// Test logging behavior based on configuration
void test_logging_behavior()
{
    std::cout << "=== Testing Logging Behavior ===\n";

    auto& config = GLM_EXCEPTION_CONFIG;
    
    // Test 1: Log level filtering
    std::cout << "1. Testing log level filtering...\n";
    
    config.set_min_log_level(glm::log_level::WARNING);
    
    // These logs should not be visible
    GLM_LOG_DEBUG("This is a debug message");
    GLM_LOG_INFO("This is an info message");
    
    // These logs should be visible
    GLM_LOG_WARNING("This is a warning message (should be visible)");
    GLM_LOG_ERROR("This is an error message (should be visible)");
    GLM_LOG_FATAL("This is a fatal message (should be visible)");
    
    std::cout << "   ✓ Log level filtering test completed\n";

    // Test 2: Logging disabled
    std::cout << "\n2. Testing logging disabled...\n";
    
    config.set_logging_enabled(false);
    GLM_LOG_ERROR("This error message should not be visible when logging is disabled");
    std::cout << "   ✓ Logging disabled test completed\n";
    
    config.set_logging_enabled(true);

    // Test 3: Multiple log targets
    std::cout << "\n3. Testing multiple log targets...\n";
    
    auto file_target = std::make_shared<glm::file_log_target>("multi_target_test.log");
    config.add_log_target(file_target);
    
    GLM_LOG_INFO("This message should appear in both console and file");
    
    // Verify the message was written to file
    std::ifstream log_file("multi_target_test.log");
    if (log_file.is_open())
    {
        std::string line;
        bool found = false;
        while (std::getline(log_file, line))
        {
            if (line.find("This message should appear in both console and file") != std::string::npos)
            {
                found = true;
                break;
            }
        }
        log_file.close();
        
        if (found)
        {
            std::cout << "   ✓ Message correctly written to file log target\n";
        }
        else
        {
            std::cout << "   ✗ Message not found in file log\n";
        }
    }
    else
    {
        std::cout << "   ✗ Failed to open log file\n";
    }
    
    config.remove_log_target(file_target);
    std::remove("multi_target_test.log");

    std::cout << "\n=== Logging Behavior Tests Complete ===\n\n";
}

// Test diagnostic behavior based on configuration
void test_diagnostic_behavior()
{
    std::cout << "=== Testing Diagnostic Behavior ===\n";

    auto& config = GLM_EXCEPTION_CONFIG;
    
    // Test 1: Diagnostics disabled
    std::cout << "1. Testing diagnostics disabled...\n";
    
    config.set_diagnostics_enabled(false);
    
    // Register a metric
    GLM_REGISTER_COUNTER_METRIC("test_counter", "Test counter metric");
    GLM_INCREMENT_COUNTER("test_counter", 1);
    
    // Generate report (should be empty)
    std::string report = glm::diagnostic_system::get_instance().generate_report();
    if (report.find("test_counter") == std::string::npos)
    {
        std::cout << "   ✓ Diagnostics correctly disabled\n";
    }
    else
    {
        std::cout << "   ✗ Diagnostics still active when disabled\n";
    }
    
    // Test 2: Diagnostics enabled
    std::cout << "\n2. Testing diagnostics enabled...\n";
    
    config.set_diagnostics_enabled(true);
    
    // Increment counter again
    GLM_INCREMENT_COUNTER("test_counter", 1);
    
    // Generate report (should contain the counter)
    report = glm::diagnostic_system::get_instance().generate_report();
    if (report.find("test_counter") != std::string::npos)
    {
        std::cout << "   ✓ Diagnostics correctly enabled\n";
        std::cout << "   - Report contains test_counter metric\n";
    }
    else
    {
        std::cout << "   ✗ Diagnostics not working when enabled\n";
    }
    
    // Test 3: Auto reporting
    std::cout << "\n3. Testing auto reporting...\n";
    
    config.set_auto_reporting_enabled(true);
    config.set_auto_reporting_interval(1); // 1 second
    config.set_auto_report_path("./");
    
    std::cout << "   ✓ Auto reporting configuration set\n";
    std::cout << "   - Auto reporting enabled: " << (config.is_auto_reporting_enabled() ? "true" : "false") << "\n";
    std::cout << "   - Auto reporting interval: " << config.get_auto_reporting_interval() << " seconds\n";
    
    config.set_auto_reporting_enabled(false);

    std::cout << "\n=== Diagnostic Behavior Tests Complete ===\n\n";
}

// Test performance impact of configuration
void test_performance_impact()
{
    std::cout << "=== Testing Performance Impact ===\n";

    const int iterations = 100000;
    
    // Test 1: Exception handling enabled vs disabled
    std::cout << "1. Testing exception handling performance...\n";
    
    auto& config = GLM_EXCEPTION_CONFIG;
    config.set_exception_mode(glm::exception_mode::STRICT);
    
    auto start = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < iterations; ++i)
    {
        try
        {
            glm::mat4 m = glm::mat4(1.0f);
            m[0][0] = 1.0f + i * 0.0001f;
            glm::mat4 inv = glm::inverse(m);
        }
        catch (const std::exception& e)
        {
            // Should not happen
        }
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration_with_exceptions = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    std::cout << "   - With exceptions enabled: " << duration_with_exceptions << " ms\n";
    
    config.set_exception_mode(glm::exception_mode::DISABLED);
    
    start = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < iterations; ++i)
    {
        glm::mat4 m = glm::mat4(1.0f);
        m[0][0] = 1.0f + i * 0.0001f;
        glm::mat4 inv = glm::inverse(m);
    }
    
    end = std::chrono::high_resolution_clock::now();
    auto duration_without_exceptions = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    std::cout << "   - With exceptions disabled: " << duration_without_exceptions << " ms\n";
    
    double overhead = ((duration_with_exceptions - duration_without_exceptions) / static_cast<double>(duration_without_exceptions)) * 100;
    std::cout << "   - Exception handling overhead: " << std::fixed << std::setprecision(2) << overhead << "%\n";
    
    // Test 2: Logging enabled vs disabled
    std::cout << "\n2. Testing logging performance...\n";
    
    config.set_logging_enabled(true);
    config.set_min_log_level(glm::log_level::ERROR);
    
    start = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < iterations; ++i)
    {
        GLM_LOG_ERROR("Performance test log message");
    }
    
    end = std::chrono::high_resolution_clock::now();
    auto duration_with_logging = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    std::cout << "   - With logging enabled: " << duration_with_logging << " ms\n";
    
    config.set_logging_enabled(false);
    
    start = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < iterations; ++i)
    {
        GLM_LOG_ERROR("Performance test log message (should not be logged)");
    }
    
    end = std::chrono::high_resolution_clock::now();
    auto duration_without_logging = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    std::cout << "   - With logging disabled: " << duration_without_logging << " ms\n";
    
    overhead = ((duration_with_logging - duration_without_logging) / static_cast<double>(duration_without_logging)) * 100;
    std::cout << "   - Logging overhead: " << std::fixed << std::setprecision(2) << overhead << "%\n";
    
    // Test 3: Diagnostics enabled vs disabled
    std::cout << "\n3. Testing diagnostics performance...\n";
    
    config.set_diagnostics_enabled(true);
    GLM_REGISTER_COUNTER_METRIC("perf_counter", "Performance test counter");
    
    start = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < iterations; ++i)
    {
        GLM_INCREMENT_COUNTER("perf_counter", 1);
    }
    
    end = std::chrono::high_resolution_clock::now();
    auto duration_with_diagnostics = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    std::cout << "   - With diagnostics enabled: " << duration_with_diagnostics << " ms\n";
    
    config.set_diagnostics_enabled(false);
    
    start = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < iterations; ++i)
    {
        GLM_INCREMENT_COUNTER("perf_counter", 1);
    }
    
    end = std::chrono::high_resolution_clock::now();
    auto duration_without_diagnostics = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    std::cout << "   - With diagnostics disabled: " << duration_without_diagnostics << " ms\n";
    
    overhead = ((duration_with_diagnostics - duration_without_diagnostics) / static_cast<double>(duration_without_diagnostics)) * 100;
    std::cout << "   - Diagnostics overhead: " << std::fixed << std::setprecision(2) << overhead << "%\n";
    
    std::cout << "\n=== Performance Impact Tests Complete ===\n\n";
}

int main()
{
    std::cout << "GLM Exception Configuration Tests\n";
    std::cout << "================================\n\n";
    
    // Initialize configuration
    if (!glm::exception_config_manager::initialize())
    {
        std::cerr << "Failed to initialize GLM exception configuration manager\n";
        return 1;
    }
    
    // Run all tests
    test_config_loading();
    test_exception_behavior();
    test_logging_behavior();
    test_diagnostic_behavior();
    test_performance_impact();
    
    // Shutdown configuration manager
    glm::exception_config_manager::shutdown();
    
    std::cout << "All tests completed!\n";
    
    return 0;
}

// Expected output:
// GLM Exception Configuration Tests
// ================================
// 
// === Testing Configuration Loading ===
// 1. Testing default configuration...
//    ✓ Default configuration loaded successfully
//    - Exception mode: Strict
//    - Logging enabled: true
//    - Diagnostics enabled: true
// 
// 2. Testing save and load configuration...
//    ✓ Configuration saved successfully
//    ✓ Configuration loaded successfully
//    - Exception mode: Relaxed
//    - Min log level: Debug
//    - Default timeout: 5000
//    - Max retries: 5
// 
// 3. Testing exception enable/disable...
//    - Singular matrix exception enabled: false
//    - Singular matrix exception enabled after re-enable: true
// 
// 4. Testing log targets...
//    - Number of log targets: 1
//    - Number of log targets after adding file: 2
//    - Number of log targets after removing file: 1
// 
// 5. Testing configuration validation...
//    ✓ Configuration is valid
// 
// === Configuration Loading Tests Complete ===
// 
// ... and so on for other test sections