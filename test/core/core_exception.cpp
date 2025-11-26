#define GLM_FORCE_EXCEPTIONS
#include <glm/glm.hpp>
#include <glm/ext/vector_float4.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/gtc/random.hpp>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <thread>
#include <chrono>

using namespace glm;

// Test exception callback
static bool exception_caught = false;
static std::string last_exception_message;
static const char* last_exception_file;
static int last_exception_line;
static const char* last_exception_function;

void exception_callback(const exception& ex)
{
    exception_caught = true;
    last_exception_message = ex.what();
    last_exception_file = ex.file();
    last_exception_line = ex.line();
    last_exception_function = ex.function();
    std::cout << "Exception callback called: " << ex.what() << " at " << ex.file() << ":" << ex.line() << " in " << ex.function() << std::endl;
}

// Test log callback
static std::vector<std::pair<log_level, std::string>> log_messages;

void log_callback(log_level level, const std::string& message)
{
    log_messages.emplace_back(level, message);
    const char* level_str;
    switch (level)
    {
    case log_level::DEBUG:
        level_str = "DEBUG";
        break;
    case log_level::INFO:
        level_str = "INFO";
        break;
    case log_level::WARN:
        level_str = "WARN";
        break;
    case log_level::ERROR:
        level_str = "ERROR";
        break;
    case log_level::FATAL:
        level_str = "FATAL";
        break;
    default:
        level_str = "UNKNOWN";
        break;
    }
    std::cout << "[" << level_str << "] " << message << std::endl;
}

// Test diagnostic callback
static std::vector<diagnostic_info> diagnostic_infos;

void diagnostic_callback(const diagnostic_info& info)
{
    diagnostic_infos.push_back(info);
    std::cout << "Diagnostic: Operation='" << info.operation << "', Parameters='" << info.parameters << "', Duration=" << info.duration.count() << "ns, PrecisionLoss=" << info.precision_loss << ", Success=" << (info.success ? "true" : "false") << ", CPUUsage=" << info.cpu_usage << "%, MemoryUsage=" << info.memory_usage << " bytes" << std::endl;
}

int main()
{
    int Error = 0;

    // Set callbacks
    set_exception_callback(exception_callback);
    set_log_callback(log_callback);
    set_diagnostic_callback(diagnostic_callback);
    set_log_level(log_level::DEBUG);
    enable_diagnostics(true);

    // Test 1: Null pointer exception
    std::cout << "\nTest 1: Null pointer exception" << std::endl;
    exception_caught = false;
    last_exception_message.clear();
    try
    {
        float* ptr = nullptr;
        GLM_CHECK_NULL(ptr, "Null pointer detected");
        Error++;
    }
    catch (const null_pointer_exception& ex)
    {
        std::cout << "Caught expected null_pointer_exception: " << ex.what() << " at " << ex.file() << ":" << ex.line() << " in " << ex.function() << std::endl;
        if (ex.what() != std::string("Null pointer detected"))
            Error++;
        if (!exception_caught)
            Error++;
        if (last_exception_message != "Null pointer detected")
            Error++;
        if (ex.file() == nullptr)
            Error++;
        if (ex.line() == 0)
            Error++;
        if (ex.function() == nullptr)
            Error++;
    }
    catch (...)
    {
        std::cout << "Caught unexpected exception type" << std::endl;
        Error++;
    }

    // Test 2: Invalid argument exception
    std::cout << "\nTest 2: Invalid argument exception" << std::endl;
    exception_caught = false;
    last_exception_message.clear();
    try
    {
        float value = -1.0f;
        GLM_CHECK_ARGUMENT(value >= 0.0f, "Value must be non-negative");
        Error++;
    }
    catch (const invalid_argument_exception& ex)
    {
        std::cout << "Caught expected invalid_argument_exception: " << ex.what() << std::endl;
        if (ex.what() != std::string("Value must be non-negative"))
            Error++;
        if (!exception_caught)
            Error++;
        if (last_exception_message != "Value must be non-negative")
            Error++;
    }
    catch (...)
    {
        std::cout << "Caught unexpected exception type" << std::endl;
        Error++;
    }

    // Test 3: Out of range exception
    std::cout << "\nTest 3: Out of range exception" << std::endl;
    exception_caught = false;
    last_exception_message.clear();
    try
    {
        int index = 5;
        int size = 5;
        GLM_CHECK_RANGE(index < size, "Index out of range");
        Error++;
    }
    catch (const out_of_range_exception& ex)
    {
        std::cout << "Caught expected out_of_range_exception: " << ex.what() << std::endl;
        if (ex.what() != std::string("Index out of range"))
            Error++;
        if (!exception_caught)
            Error++;
        if (last_exception_message != "Index out of range")
            Error++;
    }
    catch (...)
    {
        std::cout << "Caught unexpected exception type" << std::endl;
        Error++;
    }

    // Test 4: Logging
    std::cout << "\nTest 4: Logging" << std::endl;
    log_messages.clear();
    GLM_LOG(log_level::DEBUG, "Debug message");
    GLM_LOG(log_level::INFO, "Info message");
    GLM_LOG(log_level::WARN, "Warn message");
    GLM_LOG(log_level::ERROR, "Error message");
    GLM_LOG(log_level::FATAL, "Fatal message");
    if (log_messages.size() != 5)
        Error++;

    // Test 5: Diagnostics
    std::cout << "\nTest 5: Diagnostics" << std::endl;
    diagnostic_infos.clear();
    GLM_DIAGNOSTIC_START("vec4_add", "a=(1,2,3,4), b=(5,6,7,8)");
    vec4 a(1.0f, 2.0f, 3.0f, 4.0f);
    vec4 b(5.0f, 6.0f, 7.0f, 8.0f);
    vec4 c = a + b;
    GLM_DIAGNOSTIC_END(true, 0.0);
    if (diagnostic_infos.size() != 1)
        Error++;
    if (diagnostic_infos[0].operation != "vec4_add")
        Error++;
    if (diagnostic_infos[0].success != true)
        Error++;

    // Test 6: Timeout configuration
    std::cout << "\nTest 6: Timeout configuration" << std::endl;
    timeout_config config;
    config.duration = std::chrono::milliseconds(500);
    config.max_retries = 5;
    config.retry_delay = std::chrono::milliseconds(50);
    set_default_timeout_config(config);
    timeout_config retrieved = get_default_timeout_config();
    if (retrieved.duration != std::chrono::milliseconds(500))
        Error++;
    if (retrieved.max_retries != 5)
        Error++;
    if (retrieved.retry_delay != std::chrono::milliseconds(50))
        Error++;

    // Test 7: Log level
    std::cout << "\nTest 7: Log level" << std::endl;
    set_log_level(log_level::ERROR);
    log_messages.clear();
    GLM_LOG(log_level::DEBUG, "Should not be logged");
    GLM_LOG(log_level::INFO, "Should not be logged");
    GLM_LOG(log_level::WARN, "Should not be logged");
    GLM_LOG(log_level::ERROR, "Should be logged");
    GLM_LOG(log_level::FATAL, "Should be logged");
    if (log_messages.size() != 2)
        Error++;

    // Test 8: Diagnostics enable/disable
    std::cout << "\nTest 8: Diagnostics enable/disable" << std::endl;
    enable_diagnostics(false);
    diagnostic_infos.clear();
    GLM_DIAGNOSTIC_START("vec4_sub", "a=(8,7,6,5), b=(4,3,2,1)");
    vec4 d(8.0f, 7.0f, 6.0f, 5.0f);
    vec4 e(4.0f, 3.0f, 2.0f, 1.0f);
    vec4 f = d - e;
    GLM_DIAGNOSTIC_END(true, 0.0);
    if (diagnostic_infos.size() != 0)
        Error++;
    enable_diagnostics(true);

    // Test 9: Overflow exception
    std::cout << "\nTest 9: Overflow exception" << std::endl;
    exception_caught = false;
    last_exception_message.clear();
    try
    {
        int max_int = std::numeric_limits<int>::max();
        GLM_CHECK_OVERFLOW(max_int + 1 > max_int, "Integer overflow detected");
        Error++;
    }
    catch (const overflow_exception& ex)
    {
        std::cout << "Caught expected overflow_exception: " << ex.what() << std::endl;
        if (ex.what() != std::string("Integer overflow detected"))
            Error++;
        if (!exception_caught)
            Error++;
        if (last_exception_message != "Integer overflow detected")
            Error++;
    }
    catch (...)
    {
        std::cout << "Caught unexpected exception type" << std::endl;
        Error++;
    }

    // Test 10: Underflow exception
    std::cout << "\nTest 10: Underflow exception" << std::endl;
    exception_caught = false;
    last_exception_message.clear();
    try
    {
        float min_float = std::numeric_limits<float>::min();
        GLM_CHECK_UNDERFLOW(min_float / 2.0f < min_float && min_float / 2.0f != 0.0f, "Floating-point underflow detected");
        Error++;
    }
    catch (const underflow_exception& ex)
    {
        std::cout << "Caught expected underflow_exception: " << ex.what() << std::endl;
        if (ex.what() != std::string("Floating-point underflow detected"))
            Error++;
        if (!exception_caught)
            Error++;
        if (last_exception_message != "Floating-point underflow detected")
            Error++;
    }
    catch (...)
    {
        std::cout << "Caught unexpected exception type" << std::endl;
        Error++;
    }

    // Test 11: IO exception
    std::cout << "\nTest 11: IO exception" << std::endl;
    exception_caught = false;
    last_exception_message.clear();
    try
    {
        GLM_THROW(io_exception("File not found"));
        Error++;
    }
    catch (const io_exception& ex)
    {
        std::cout << "Caught expected io_exception: " << ex.what() << std::endl;
        if (ex.what() != std::string("File not found"))
            Error++;
        if (!exception_caught)
            Error++;
        if (last_exception_message != "File not found")
            Error++;
    }
    catch (...)
    {
        std::cout << "Caught unexpected exception type" << std::endl;
        Error++;
    }

    // Test 12: Timeout exception
    std::cout << "\nTest 12: Timeout exception" << std::endl;
    exception_caught = false;
    last_exception_message.clear();
    try
    {
        GLM_THROW(timeout_exception("Operation timed out"));
        Error++;
    }
    catch (const timeout_exception& ex)
    {
        std::cout << "Caught expected timeout_exception: " << ex.what() << std::endl;
        if (ex.what() != std::string("Operation timed out"))
            Error++;
        if (!exception_caught)
            Error++;
        if (last_exception_message != "Operation timed out")
            Error++;
    }
    catch (...)
    {
        std::cout << "Caught unexpected exception type" << std::endl;
        Error++;
    }

    // Test 13: Memory exception
    std::cout << "\nTest 13: Memory exception" << std::endl;
    exception_caught = false;
    last_exception_message.clear();
    try
    {
        GLM_THROW(memory_exception("Out of memory"));
        Error++;
    }
    catch (const memory_exception& ex)
    {
        std::cout << "Caught expected memory_exception: " << ex.what() << std::endl;
        if (ex.what() != std::string("Out of memory"))
            Error++;
        if (!exception_caught)
            Error++;
        if (last_exception_message != "Out of memory")
            Error++;
    }
    catch (...)
    {
        std::cout << "Caught unexpected exception type" << std::endl;
        Error++;
    }

    // Test 14: Generic exception
    std::cout << "\nTest 14: Generic exception" << std::endl;
    exception_caught = false;
    last_exception_message.clear();
    try
    {
        GLM_THROW(exception("Generic exception"));
        Error++;
    }
    catch (const exception& ex)
    {
        std::cout << "Caught expected exception: " << ex.what() << std::endl;
        if (ex.what() != std::string("Generic exception"))
            Error++;
        if (!exception_caught)
            Error++;
        if (last_exception_message != "Generic exception")
            Error++;
    }
    catch (...)
    {
        std::cout << "Caught unexpected exception type" << std::endl;
        Error++;
    }

    // Test 15: Nested diagnostics
    std::cout << "\nTest 15: Nested diagnostics" << std::endl;
    diagnostic_infos.clear();
    GLM_DIAGNOSTIC_START("matrix_multiply", "mat4 * mat4");
    mat4 m1 = mat4(1.0f);
    mat4 m2 = mat4(2.0f);
    GLM_DIAGNOSTIC_START("vec4_transform", "vec4 * mat4");
    vec4 v(1.0f, 2.0f, 3.0f, 4.0f);
    vec4 transformed = m1 * v;
    GLM_DIAGNOSTIC_END(true, 0.0);
    mat4 result = m1 * m2;
    GLM_DIAGNOSTIC_END(true, 0.0);
    if (diagnostic_infos.size() != 2)
        Error++;
    if (diagnostic_infos[0].operation != "vec4_transform")
        Error++;
    if (diagnostic_infos[1].operation != "matrix_multiply")
        Error++;

    // Test 16: Precision loss diagnostic
    std::cout << "\nTest 16: Precision loss diagnostic" << std::endl;
    diagnostic_infos.clear();
    GLM_DIAGNOSTIC_START("float_conversion", "double to float");
    double d_val = 123456789.123456789;
    float f_val = static_cast<float>(d_val);
    double precision_loss = std::abs(d_val - static_cast<double>(f_val)) / d_val;
    GLM_DIAGNOSTIC_END(true, precision_loss);
    if (diagnostic_infos.size() != 1)
        Error++;
    if (diagnostic_infos[0].precision_loss != precision_loss)
        Error++;

    // Test 17: Failed operation diagnostic
    std::cout << "\nTest 17: Failed operation diagnostic" << std::endl;
    diagnostic_infos.clear();
    GLM_DIAGNOSTIC_START("matrix_inverse", "singular matrix");
    mat4 singular_mat(0.0f);
    bool success = false;
    try
    {
        mat4 inverse = inverse(singular_mat);
        success = true;
    }
    catch (...)
    {
        success = false;
    }
    GLM_DIAGNOSTIC_END(success, 0.0);
    if (diagnostic_infos.size() != 1)
        Error++;
    if (diagnostic_infos[0].success != success)
        Error++;

    // Test 18: Concurrent callback access
    std::cout << "\nTest 18: Concurrent callback access" << std::endl;
    std::vector<std::thread> threads;
    for (int i = 0; i < 10; ++i)
    {
        threads.emplace_back([i]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            GLM_LOG(log_level::INFO, "Thread " << i << " message");
        });
    }
    for (auto& thread : threads)
    {
        thread.join();
    }
    if (log_messages.size() < 10)
        Error++;

    // Test 19: Callback removal
    std::cout << "\nTest 19: Callback removal" << std::endl;
    set_exception_callback(nullptr);
    exception_caught = false;
    try
    {
        float* ptr = nullptr;
        GLM_CHECK_NULL(ptr, "Null pointer with no callback");
        Error++;
    }
    catch (const null_pointer_exception& ex)
    {
        std::cout << "Caught expected null_pointer_exception even with no callback: " << ex.what() << std::endl;
        if (exception_caught)
            Error++;
    }
    catch (...)
    {
        std::cout << "Caught unexpected exception type" << std::endl;
        Error++;
    }
    set_exception_callback(exception_callback);

    // Test 20: Default timeout values
    std::cout << "\nTest 20: Default timeout values" << std::endl;
    set_default_timeout_config(timeout_config());
    timeout_config default_config = get_default_timeout_config();
    if (default_config.duration != std::chrono::milliseconds(1000))
        Error++;
    if (default_config.max_retries != 3)
        Error++;
    if (default_config.retry_delay != std::chrono::milliseconds(100))
        Error++;

    // Test 21: Exception with inner exception
    std::cout << "\nTest 21: Exception with inner exception" << std::endl;
    exception_caught = false;
    last_exception_message.clear();
    try
    {
        try
        {
            float* ptr = nullptr;
            GLM_CHECK_NULL(ptr, "Inner null pointer");
        }
        catch (const std::exception& inner)
        {
            GLM_THROW_WITH_INNER(invalid_argument_exception("Outer exception with inner"), inner, __FILE__, __LINE__, __FUNCTION__);
        }
        Error++;
    }
    catch (const invalid_argument_exception& ex)
    {
        std::cout << "Caught expected invalid_argument_exception: " << ex.what() << std::endl;
        if (ex.what() != std::string("Outer exception with inner"))
            Error++;
        if (!exception_caught)
            Error++;
        if (last_exception_message != "Outer exception with inner")
            Error++;
        if (ex.inner_exception() == nullptr)
            Error++;
    }
    catch (...)
    {
        std::cout << "Caught unexpected exception type" << std::endl;
        Error++;
    }

    // Test 22: System information in diagnostics
    std::cout << "\nTest 22: System information in diagnostics" << std::endl;
    diagnostic_infos.clear();
    GLM_DIAGNOSTIC_START("system_info_test", "Testing CPU and memory usage");
    // Do some work to generate CPU usage
    for (int i = 0; i < 1000000; ++i)
    {
        volatile float f = i * 0.1f;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    GLM_DIAGNOSTIC_END(true, 0.0);
    if (diagnostic_infos.size() != 1)
        Error++;
    if (diagnostic_infos[0].cpu_usage < 0.0 || diagnostic_infos[0].cpu_usage > 100.0)
        Error++;
    if (diagnostic_infos[0].memory_usage == 0)
        Error++;

    std::cout << "\nTotal errors: " << Error << std::endl;

    return Error;
}
