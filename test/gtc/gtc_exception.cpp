#define GLM_FORCE_SWIZZLE
#include <glm/gtc/exception.hpp>
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/random.hpp>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <cmath>

#if GLM_COMPILER & GLM_COMPILER_CLANG
#   pragma clang diagnostic push
#   pragma clang diagnostic ignored "-Wglobal-constructors"
#   pragma clang diagnostic ignored "-Wunused-variable"
#endif

static bool test_exception_thrown = false;
static glm::exception last_exception;

static void custom_exception_callback(const glm::exception& e)
{
    test_exception_thrown = true;
    last_exception = e;
}

static void reset_test_state()
{
    test_exception_thrown = false;
    glm::reset_exception_callback();
    glm::exception_config config = glm::get_exception_config();
    config.enabled = true;
    config.min_severity = glm::exception_severity::ERROR;
    config.log_to_console = false;
    config.log_to_file = false;
    glm::set_exception_config(config);
}

int test_null_pointer_exception()
{
    reset_test_state();
    
    try
    {
        float* null_ptr = nullptr;
        GLM_CHECK_NULL(null_ptr, "Null pointer detected");
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.type() != glm::exception_type::NULL_POINTER)
            return 1;
        if(e.severity() != glm::exception_severity::ERROR)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_division_by_zero_exception()
{
    reset_test_state();
    
    try
    {
        float denominator = 0.0f;
        GLM_CHECK_DIVISION_BY_ZERO(denominator, "Division by zero detected");
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.type() != glm::exception_type::DIVISION_BY_ZERO)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_numeric_overflow_exception()
{
    reset_test_state();
    
    try
    {
        float result = std::numeric_limits<float>::max() * 2.0f;
        GLM_CHECK_OVERFLOW(result, "Numeric overflow detected");
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.type() != glm::exception_type::NUMERIC_OVERFLOW)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_custom_exception_callback()
{
    reset_test_state();
    
    glm::set_exception_callback(custom_exception_callback);
    
    float* null_ptr = nullptr;
    GLM_CHECK_NULL(null_ptr, "Null pointer detected");
    
    if(!test_exception_thrown)
        return 1;
    if(last_exception.type() != glm::exception_type::NULL_POINTER)
        return 1;
    
    return 0;
}

int test_exception_config_min_severity()
{
    reset_test_state();
    
    glm::exception_config config = glm::get_exception_config();
    config.min_severity = glm::exception_severity::FATAL;
    glm::set_exception_config(config);
    
    try
    {
        float* null_ptr = nullptr;
        GLM_CHECK_NULL(null_ptr, "Null pointer detected");
        return 0; // Should not throw
    }
    catch(...)
    {
        return 1;
    }
}

int test_exception_config_disabled()
{
    reset_test_state();
    
    glm::exception_config config = glm::get_exception_config();
    config.enabled = false;
    glm::set_exception_config(config);
    
    try
    {
        float* null_ptr = nullptr;
        GLM_CHECK_NULL(null_ptr, "Null pointer detected");
        return 0; // Should not throw
    }
    catch(...)
    {
        return 1;
    }
}

int test_exception_context()
{
    reset_test_state();
    
    try
    {
        GLM_THROW(glm::exception_severity::ERROR, glm::exception_type::INVALID_PARAMETER, "Invalid parameter");
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.context().function_name.empty())
            return 1;
        if(e.context().file_name.empty())
            return 1;
        if(e.context().line_number == 0)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_info_exception()
{
    reset_test_state();
    
    glm::exception_config config = glm::get_exception_config();
    config.min_severity = glm::exception_severity::INFO;
    glm::set_exception_config(config);
    
    try
    {
        GLM_THROW(glm::exception_severity::INFO, glm::exception_type::UNKNOWN, "Info message");
        return 0; // Should not throw
    }
    catch(...)
    {
        return 1;
    }
}

int test_warn_exception()
{
    reset_test_state();
    
    glm::exception_config config = glm::get_exception_config();
    config.min_severity = glm::exception_severity::WARN;
    glm::set_exception_config(config);
    
    try
    {
        GLM_THROW(glm::exception_severity::WARN, glm::exception_type::UNKNOWN, "Warning message");
        return 0; // Should not throw
    }
    catch(...)
    {
        return 1;
    }
}

int test_fatal_exception()
{
    reset_test_state();
    
    try
    {
        GLM_THROW(glm::exception_severity::FATAL, glm::exception_type::UNKNOWN, "Fatal error");
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.severity() != glm::exception_severity::FATAL)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_invalid_memory_access_exception()
{
    reset_test_state();
    
    try
    {
        GLM_THROW(glm::exception_severity::ERROR, glm::exception_type::INVALID_MEMORY_ACCESS, "Invalid memory access");
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.type() != glm::exception_type::INVALID_MEMORY_ACCESS)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_io_timeout_exception()
{
    reset_test_state();
    
    try
    {
        GLM_THROW(glm::exception_severity::ERROR, glm::exception_type::IO_TIMEOUT, "IO timeout");
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.type() != glm::exception_type::IO_TIMEOUT)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_network_timeout_exception()
{
    reset_test_state();
    
    try
    {
        GLM_THROW(glm::exception_severity::ERROR, glm::exception_type::NETWORK_TIMEOUT, "Network timeout");
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.type() != glm::exception_type::NETWORK_TIMEOUT)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_precision_loss_exception()
{
    reset_test_state();
    
    try
    {
        GLM_THROW(glm::exception_severity::WARN, glm::exception_type::PRECISION_LOSS, "Precision loss detected");
        return 0; // Should not throw
    }
    catch(...)
    {
        return 1;
    }
}

int test_performance_degrade_exception()
{
    reset_test_state();
    
    try
    {
        GLM_THROW(glm::exception_severity::WARN, glm::exception_type::PERFORMANCE_DEGRADE, "Performance degradation detected");
        return 0; // Should not throw
    }
    catch(...)
    {
        return 1;
    }
}

int test_resource_not_found_exception()
{
    reset_test_state();
    
    try
    {
        GLM_THROW(glm::exception_severity::ERROR, glm::exception_type::RESOURCE_NOT_FOUND, "Resource not found");
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.type() != glm::exception_type::RESOURCE_NOT_FOUND)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_resource_load_failed_exception()
{
    reset_test_state();
    
    try
    {
        GLM_THROW(glm::exception_severity::ERROR, glm::exception_type::RESOURCE_LOAD_FAILED, "Resource load failed");
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.type() != glm::exception_type::RESOURCE_LOAD_FAILED)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_extension_not_available_exception()
{
    reset_test_state();
    
    try
    {
        GLM_THROW(glm::exception_severity::ERROR, glm::exception_type::EXTENSION_NOT_AVAILABLE, "Extension not available");
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.type() != glm::exception_type::EXTENSION_NOT_AVAILABLE)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_exception_message()
{
    reset_test_state();
    
    try
    {
        std::string test_message = "Custom test message";
        GLM_THROW(glm::exception_severity::ERROR, glm::exception_type::UNKNOWN, test_message);
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(std::string(e.what()) != "Custom test message")
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_exception_severity_order()
{
    reset_test_state();
    
    glm::exception_config config = glm::get_exception_config();
    config.min_severity = glm::exception_severity::WARN;
    glm::set_exception_config(config);
    
    // Should not throw
    GLM_THROW(glm::exception_severity::INFO, glm::exception_type::UNKNOWN, "Info message");
    
    // Should not throw
    GLM_THROW(glm::exception_severity::WARN, glm::exception_type::UNKNOWN, "Warning message");
    
    try
    {
        GLM_THROW(glm::exception_severity::ERROR, glm::exception_type::UNKNOWN, "Error message");
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_exception_type_count()
{
    reset_test_state();
    
    // Test that all exception types are properly handled
    std::vector<glm::exception_type> types = {
        glm::exception_type::UNKNOWN,
        glm::exception_type::NULL_POINTER,
        glm::exception_type::NUMERIC_OVERFLOW,
        glm::exception_type::NUMERIC_UNDERFLOW,
        glm::exception_type::DIVISION_BY_ZERO,
        glm::exception_type::INVALID_MEMORY_ACCESS,
        glm::exception_type::IO_TIMEOUT,
        glm::exception_type::NETWORK_TIMEOUT,
        glm::exception_type::INVALID_PARAMETER,
        glm::exception_type::PRECISION_LOSS,
        glm::exception_type::PERFORMANCE_DEGRADE,
        glm::exception_type::RESOURCE_NOT_FOUND,
        glm::exception_type::RESOURCE_LOAD_FAILED,
        glm::exception_type::EXTENSION_NOT_AVAILABLE
    };
    
    for(auto type : types)
    {
        try
        {
            GLM_THROW(glm::exception_severity::ERROR, type, "Test exception type");
            return 1; // Should not reach here
        }
        catch(const glm::exception& e)
        {
            if(e.type() != type)
                return 1;
        }
        catch(...)
        {
            return 1;
        }
    }
    
    return 0;
}

int test_normalize_zero_vector_exception()
{
    reset_test_state();
    
    try
    {
        glm::vec3 zero_vector(0.0f, 0.0f, 0.0f);
        glm::vec3 normalized = glm::normalize(zero_vector);
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.type() != glm::exception_type::NUMERIC_OVERFLOW)
            return 1;
        if(e.severity() != glm::exception_severity::ERROR)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int test_inverse_transpose_zero_determinant_exception()
{
    reset_test_state();
    
    try
    {
        // Create a matrix with zero determinant
        glm::mat3 zero_det_matrix(0.0f, 1.0f, 2.0f,
                                 3.0f, 4.0f, 5.0f,
                                 6.0f, 7.0f, 8.0f);
        glm::mat3 inverse = glm::inverseTranspose(zero_det_matrix);
        return 1; // Should not reach here
    }
    catch(const glm::exception& e)
    {
        if(e.type() != glm::exception_type::NUMERIC_OVERFLOW)
            return 1;
        if(e.severity() != glm::exception_severity::ERROR)
            return 1;
        return 0;
    }
    catch(...)
    {
        return 1;
    }
}

int main()
{
    int errors = 0;
    
    errors += test_null_pointer_exception();
    errors += test_division_by_zero_exception();
    errors += test_numeric_overflow_exception();
    errors += test_custom_exception_callback();
    errors += test_exception_config_min_severity();
    errors += test_exception_config_disabled();
    errors += test_exception_context();
    errors += test_info_exception();
    errors += test_warn_exception();
    errors += test_fatal_exception();
    errors += test_invalid_memory_access_exception();
    errors += test_io_timeout_exception();
    errors += test_network_timeout_exception();
    errors += test_precision_loss_exception();
    errors += test_performance_degrade_exception();
    errors += test_resource_not_found_exception();
    errors += test_resource_load_failed_exception();
    errors += test_extension_not_available_exception();
    errors += test_exception_message();
    errors += test_exception_severity_order();
    errors += test_exception_type_count();
    errors += test_normalize_zero_vector_exception();
    errors += test_inverse_transpose_zero_determinant_exception();
    
    if(errors == 0)
        std::cout << "All tests passed!" << std::endl;
    else
        std::cout << "Tests failed: " << errors << std::endl;
    
    return errors;
}

#if GLM_COMPILER & GLM_COMPILER_CLANG
#   pragma clang diagnostic pop
#endif
