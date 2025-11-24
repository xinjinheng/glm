#pragma once

#include "detail/setup.hpp"
#include <stdexcept>
#include <string>
#include <functional>
#include <source_location>

namespace glm
{
    /// @defgroup exception Exception handling
    /// @brief Exception handling and error reporting functionality
    /// @ingroup core

    /// @addtogroup exception
    /// @{

    /// Exception severity levels
    enum class exception_severity
    {
        debug,      ///< Debug information
        info,       ///< Informational message
        warn,       ///< Warning message
        error,      ///< Error message
        fatal       ///< Fatal error message
    };

    /// Exception type
    enum class exception_type
    {
        null_pointer,       ///< Null pointer exception
        invalid_argument,   ///< Invalid argument exception
        out_of_range,       ///< Out of range exception
        overflow,           ///< Overflow exception
        underflow,          ///< Underflow exception
        division_by_zero,   ///< Division by zero exception
        memory_access,      ///< Illegal memory access exception
        timeout,            ///< Timeout exception
        io_error,           ///< I/O error exception
        unknown             ///< Unknown exception type
    };

    /// Exception context information
    struct exception_context
    {
        std::string function_name;
        std::string file_name;
        int line_number;
        std::string message;
        exception_type type;
        exception_severity severity;
        
        exception_context(
            const std::string& func = "",
            const std::string& file = "",
            int line = 0,
            const std::string& msg = "",
            exception_type t = exception_type::unknown,
            exception_severity s = exception_severity::error)
            : function_name(func)
            , file_name(file)
            , line_number(line)
            , message(msg)
            , type(t)
            , severity(s)
        {}
    };

    /// Base class for all GLM exceptions
    class GLM_FUNC_DECL exception : public std::runtime_error
    {
    public:
        exception(const std::string& message,
                  const exception_context& context = exception_context())
            : std::runtime_error(message)
            , m_context(context)
        {}

        exception(const char* message,
                  const exception_context& context = exception_context())
            : std::runtime_error(message)
            , m_context(context)
        {}

        virtual ~exception() = default;

        /// Get the exception context
        const exception_context& context() const noexcept
        {
            return m_context;
        }

        /// Get the exception type
        exception_type type() const noexcept
        {
            return m_context.type;
        }

        /// Get the exception severity
        exception_severity severity() const noexcept
        {
            return m_context.severity;
        }

    private:
        exception_context m_context;
    };

    /// Null pointer exception
    class GLM_FUNC_DECL null_pointer_exception : public exception
    {
    public:
        null_pointer_exception(const std::string& message,
                              const exception_context& context = exception_context())
            : exception(message, context)
        {
            m_context.type = exception_type::null_pointer;
        }
    };

    /// Invalid argument exception
    class GLM_FUNC_DECL invalid_argument_exception : public exception
    {
    public:
        invalid_argument_exception(const std::string& message,
                                  const exception_context& context = exception_context())
            : exception(message, context)
        {
            m_context.type = exception_type::invalid_argument;
        }
    };

    /// Out of range exception
    class GLM_FUNC_DECL out_of_range_exception : public exception
    {
    public:
        out_of_range_exception(const std::string& message,
                              const exception_context& context = exception_context())
            : exception(message, context)
        {
            m_context.type = exception_type::out_of_range;
        }
    };

    /// Overflow exception
    class GLM_FUNC_DECL overflow_exception : public exception
    {
    public:
        overflow_exception(const std::string& message,
                          const exception_context& context = exception_context())
            : exception(message, context)
        {
            m_context.type = exception_type::overflow;
        }
    };

    /// Underflow exception
    class GLM_FUNC_DECL underflow_exception : public exception
    {
    public:
        underflow_exception(const std::string& message,
                           const exception_context& context = exception_context())
            : exception(message, context)
        {
            m_context.type = exception_type::underflow;
        }
    };

    /// Division by zero exception
    class GLM_FUNC_DECL division_by_zero_exception : public exception
    {
    public:
        division_by_zero_exception(const std::string& message,
                                  const exception_context& context = exception_context())
            : exception(message, context)
        {
            m_context.type = exception_type::division_by_zero;
        }
    };

    /// Illegal memory access exception
    class GLM_FUNC_DECL memory_access_exception : public exception
    {
    public:
        memory_access_exception(const std::string& message,
                               const exception_context& context = exception_context())
            : exception(message, context)
        {
            m_context.type = exception_type::memory_access;
        }
    };

    /// Timeout exception
    class GLM_FUNC_DECL timeout_exception : public exception
    {
    public:
        timeout_exception(const std::string& message,
                         const exception_context& context = exception_context())
            : exception(message, context)
        {
            m_context.type = exception_type::timeout;
            m_context.severity = exception_severity::error;
        }
    };

    /// I/O error exception
    class GLM_FUNC_DECL io_error_exception : public exception
    {
    public:
        io_error_exception(const std::string& message,
                          const exception_context& context = exception_context())
            : exception(message, context)
        {
            m_context.type = exception_type::io_error;
        }
    };

    /// Exception callback function type
    using exception_callback = std::function<void(const exception&)>;

    /// Set a custom exception callback
    GLM_FUNC_DECL void set_exception_callback(exception_callback callback);

    /// Get the current exception callback
    GLM_FUNC_DECL exception_callback get_exception_callback();

    /// Reset the exception callback to default
    GLM_FUNC_DECL void reset_exception_callback();

    /// @}

    /// @defgroup exception_macros Exception macros
    /// @brief Macros for exception handling
    /// @ingroup exception

    /// @addtogroup exception_macros
    /// @{

#ifdef GLM_ENABLE_EXCEPTIONS

    /// Throw an exception with context information
    #define GLM_THROW(exception_type, message) \
        do \
        { \
            glm::exception_context context( \
                __FUNCTION__, \
                __FILE__, \
                __LINE__, \
                message); \
            exception_type e(message, context); \
            auto callback = glm::get_exception_callback(); \
            if (callback) \
                callback(e); \
            throw e; \
        } while (false)

    /// Check for null pointer and throw if true
    #define GLM_CHECK_NULL(ptr, message) \
        do \
        { \
            if (ptr == nullptr) \
                GLM_THROW(glm::null_pointer_exception, message); \
        } while (false)

    /// Check for valid argument and throw if false
    #define GLM_CHECK_ARG(condition, message) \
        do \
        { \
            if (!(condition)) \
                GLM_THROW(glm::invalid_argument_exception, message); \
        } while (false)

    /// Check for out of range and throw if true
    #define GLM_CHECK_RANGE(index, size, message) \
        do \
        { \
            if (index >= size) \
                GLM_THROW(glm::out_of_range_exception, message); \
        } while (false)

    /// Check for division by zero and throw if true
    #define GLM_CHECK_DIVISION_BY_ZERO(value, message) \
        do \
        { \
            if (value == 0) \
                GLM_THROW(glm::division_by_zero_exception, message); \
        } while (false)

    /// Check for overflow and throw if true
    #define GLM_CHECK_OVERFLOW(value, max_value, message) \
        do \
        { \
            if (value > max_value) \
                GLM_THROW(glm::overflow_exception, message); \
        } while (false)

    /// Check for underflow and throw if true
    #define GLM_CHECK_UNDERFLOW(value, min_value, message) \
        do \
        { \
            if (value < min_value) \
                GLM_THROW(glm::underflow_exception, message); \
        } while (false)

#else // GLM_ENABLE_EXCEPTIONS

    /// When exceptions are disabled, these macros become no-ops or assert
    #ifdef NDEBUG
        #define GLM_THROW(exception_type, message) ((void)0)
        #define GLM_CHECK_NULL(ptr, message) ((void)0)
        #define GLM_CHECK_ARG(condition, message) ((void)0)
        #define GLM_CHECK_RANGE(index, size, message) ((void)0)
        #define GLM_CHECK_DIVISION_BY_ZERO(value, message) ((void)0)
        #define GLM_CHECK_OVERFLOW(value, max_value, message) ((void)0)
        #define GLM_CHECK_UNDERFLOW(value, min_value, message) ((void)0)
    #else
        #define GLM_THROW(exception_type, message) assert(false && message)
        #define GLM_CHECK_NULL(ptr, message) assert(ptr != nullptr && message)
        #define GLM_CHECK_ARG(condition, message) assert(condition && message)
        #define GLM_CHECK_RANGE(index, size, message) assert(index < size && message)
        #define GLM_CHECK_DIVISION_BY_ZERO(value, message) assert(value != 0 && message)
        #define GLM_CHECK_OVERFLOW(value, max_value, message) assert(value <= max_value && message)
        #define GLM_CHECK_UNDERFLOW(value, min_value, message) assert(value >= min_value && message)
    #endif

#endif // GLM_ENABLE_EXCEPTIONS

    /// @}
} // namespace glm