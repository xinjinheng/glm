#define GLM_ENABLE_EXCEPTIONS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <thread>
#include <chrono>

// Custom exception callback function
void custom_exception_callback(const glm::exception& e, const glm::exception_context& context)
{
    std::cerr << "\n=== Custom Exception Callback ===\n";
    std::cerr << "Exception Type: " << e.type() << "\n";
    std::cerr << "Message: " << e.what() << "\n";
    std::cerr << "Function: " << context.function_name << "\n";
    std::cerr << "File: " << context.file_name << "\n";
    std::cerr << "Line: " << context.line_number << "\n";
    std::cerr << "Operation: " << context.operation_type << "\n";
    std::cerr << "Timestamp: " << context.timestamp << "\n";
    std::cerr << "===============================\n\n";
}

// Custom diagnostic monitor
class custom_diagnostic_monitor : public glm::diagnostic_monitor
{
public:
    void on_metric_updated(const std::string& metric_name,
                          const glm::metric& metric,
                          const std::string& context) override
    {
        // Check for performance issues
        if (metric_name == "vector_normalizations")
        {
            const glm::timer_metric* timer_metric = dynamic_cast<const glm::timer_metric*>(&metric);
            if (timer_metric && timer_metric->get_average_duration() > 1000000) // > 1ms per operation
            {
                std::cerr << "WARNING: Vector normalization is slow! Average: " 
                          << timer_metric->get_average_duration() << "ns\n";
            }
        }
        
        // Check for precision issues
        if (metric_name == "matrix_multiplications")
        {
            const glm::counter_metric* counter_metric = dynamic_cast<const glm::counter_metric*>(&metric);
            if (counter_metric && counter_metric->get_value() > 1000000) // > 1 million operations
            {
                std::cerr << "INFO: High number of matrix multiplications: " 
                          << counter_metric->get_value() << "\n";
            }
        }
    }
    
    void on_exception_occurred(const glm::exception& e,
                              const glm::exception_context& context) override
    {
        std::cerr << "MONITOR: Exception detected - " << e.what() << "\n";
    }
    
    void on_report_generated(const std::string& report) override
    {
        std::cout << "\n=== Diagnostic Report Generated ===\n";
        std::cout << report << "\n";
    }
};

// Simulate a function that loads a configuration file (with timeout)
bool load_configuration_file(const std::string& filename)
{
    // Simulate network/IO delay
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));
    
    // Simulate occasional failure
    static int attempt = 0;
    attempt++;
    
    if (attempt % 3 == 0)
    {
        throw std::runtime_error("Failed to load configuration file");
    }
    
    std::cout << "Successfully loaded configuration file: " << filename << "\n";
    return true;
}

// Simulate a function that dynamically loads an extension module
bool load_extension_module(const std::string& module_name)
{
    // Simulate longer delay
    std::this_thread::sleep_for(std::chrono::milliseconds(6000));
    
    std::cout << "Successfully loaded extension module: " << module_name << "\n";
    return true;
}

int main()
{
    std::cout << "=== GLM Exception Handling and Diagnostics Example ===\n\n";
    
    // 1. Configure exception handling
    std::cout << "1. Configuring exception handling...\n";
    glm::set_exception_callback(custom_exception_callback);
    
    // 2. Configure logging
    std::cout << "\n2. Configuring logging...\n";
    glm::log_config log_config;
    log_config.level = glm::log_level::info;
    log_config.output_target = glm::log_output::both;
    log_config.log_file = "glm_example.log";
    log_config.max_file_size = 1024 * 1024; // 1MB
    log_config.max_backup_files = 3;
    log_config.format = glm::log_format::detailed;
    
    glm::log_system::get_instance().initialize(log_config);
    GLM_LOG_INFO("Example application started");
    
    // 3. Configure diagnostics
    std::cout << "\n3. Configuring diagnostics...\n";
    glm::diagnostic_system::get_instance().initialize();
    
    // Register custom monitor
    auto custom_monitor = std::make_shared<custom_diagnostic_monitor>();
    glm::diagnostic_system::get_instance().add_monitor(custom_monitor);
    
    // Register metrics
    GLM_REGISTER_COUNTER_METRIC("matrix_multiplications");
    GLM_REGISTER_COUNTER_METRIC("vector_normalizations");
    GLM_REGISTER_GAUGE_METRIC("memory_usage");
    GLM_REGISTER_TIMER_METRIC("config_loading_time");
    GLM_REGISTER_TIMER_METRIC("extension_loading_time");
    
    // 4. Test timeout handling for configuration loading
    std::cout << "\n4. Testing configuration file loading with timeout...\n";
    
    glm::timeout_config config_timeout_config;
    config_timeout_config.timeout_duration = std::chrono::milliseconds(4000);
    config_timeout_config.max_retries = 2;
    config_timeout_config.retry_delay = std::chrono::milliseconds(500);
    
    GLM_START_TIMER("config_loading_time");
    glm::timeout_result config_result = glm::timeout_util::execute_with_timeout(
        config_timeout_config,
        load_configuration_file,
        "config.json"
    );
    GLM_STOP_TIMER("config_loading_time");
    
    if (config_result == glm::timeout_result::success)
    {
        GLM_LOG_INFO("Configuration loaded successfully");
    }
    else
    {
        GLM_LOG_ERROR("Failed to load configuration: " << static_cast<int>(config_result));
    }
    
    // 5. Test timeout handling for extension loading
    std::cout << "\n5. Testing extension module loading with timeout...\n";
    
    glm::timeout_config ext_timeout_config;
    ext_timeout_config.timeout_duration = std::chrono::milliseconds(5000);
    ext_timeout_config.max_retries = 1;
    
    GLM_START_TIMER("extension_loading_time");
    glm::timeout_result ext_result = glm::timeout_util::execute_with_timeout(
        ext_timeout_config,
        load_extension_module,
        "renderer_extension.dll"
    );
    GLM_STOP_TIMER("extension_loading_time");
    
    if (ext_result == glm::timeout_result::success)
    {
        GLM_LOG_INFO("Extension loaded successfully");
    }
    else
    {
        GLM_LOG_ERROR("Failed to load extension: " << static_cast<int>(ext_result));
    }
    
    // 6. Test mathematical operations with exception handling
    std::cout << "\n6. Testing mathematical operations...\n";
    
    try
    {
        // Test 1: Normalize zero vector (should throw)
        std::cout << "  Testing normalize zero vector...\n";
        glm::vec3 zero_vec(0.0f, 0.0f, 0.0f);
        glm::vec3 normalized = glm::normalize(zero_vec);
    }
    catch (const glm::invalid_argument_exception& e)
    {
        GLM_LOG_ERROR("Normalize zero vector failed: " << e.what());
    }
    
    try
    {
        // Test 2: Matrix inversion (should succeed)
        std::cout << "  Testing matrix inversion...\n";
        glm::mat4 mat = glm::mat4(1.0f);
        mat = glm::translate(mat, glm::vec3(1.0f, 2.0f, 3.0f));
        glm::mat4 inv = glm::inverse(mat);
        
        GLM_INCREMENT_COUNTER("matrix_multiplications");
        GLM_LOG_INFO("Matrix inversion successful");
    }
    catch (const glm::exception& e)
    {
        GLM_LOG_ERROR("Matrix inversion failed: " << e.what());
    }
    
    // 7. Performance test with diagnostics
    std::cout << "\n7. Running performance test...\n";
    
    const int iterations = 100000;
    
    GLM_START_TIMER("vector_normalizations");
    for (int i = 0; i < iterations; i++)
    {
        glm::vec3 v = glm::vec3(
            glm::linearRand(-100.0f, 100.0f),
            glm::linearRand(-100.0f, 100.0f),
            glm::linearRand(-100.0f, 100.0f)
        );
        
        try
        {
            glm::vec3 normalized = glm::normalize(v);
            GLM_INCREMENT_COUNTER("vector_normalizations");
        }
        catch (const glm::exception& e)
        {
            GLM_LOG_WARN("Normalize failed: " << e.what());
        }
    }
    GLM_STOP_TIMER("vector_normalizations");
    
    // Update memory usage gauge
    GLM_SET_GAUGE("memory_usage", 512 * 1024 * 1024); // 512MB
    
    // 8. Generate diagnostic report
    std::cout << "\n8. Generating diagnostic report...\n";
    std::string report = glm::diagnostic_system::get_instance().generate_report();
    std::cout << report << "\n";
    
    // 9. Test exception with context
    std::cout << "\n9. Testing exception with custom context...\n";
    
    try
    {
        glm::exception_context context;
        context.function_name = "main";
        context.file_name = "example_exception_handling.cpp";
        context.line_number = 250;
        context.operation_type = "Custom exception test";
        context.additional_info["user_id"] = "12345";
        context.additional_info["operation"] = "test";
        
        throw glm::runtime_exception("This is a test exception with custom context", context);
    }
    catch (const glm::exception& e)
    {
        GLM_LOG_ERROR("Custom exception test: " << e.what());
    }
    
    // 10. Cleanup
    std::cout << "\n10. Cleaning up...\n";
    
    glm::diagnostic_system::get_instance().shutdown();
    glm::log_system::get_instance().shutdown();
    glm::reset_exception_callback();
    
    GLM_LOG_INFO("Example application finished");
    
    std::cout << "\n=== Example completed ===\n";
    std::cout << "Check 'glm_example.log' for detailed logs\n";
    
    return 0;
}