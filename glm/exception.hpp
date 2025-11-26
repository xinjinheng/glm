#ifndef GLM_EXCEPTION_INCLUDED
#define GLM_EXCEPTION_INCLUDED

#include "detail/setup.hpp"
#include <stdexcept>
#include <string>
#include <functional>
#include <chrono>
#include <memory>

namespace glm
{
    ///////////////////////////////////////////////////////////////////////////////////
    // Exception types

    class exception : public std::runtime_error
    {
    public:
        explicit exception(const std::string& what_arg)
            : std::runtime_error(what_arg)
            , m_file(nullptr)
            , m_line(0)
            , m_function(nullptr)
        {}

        explicit exception(const char* what_arg)
            : std::runtime_error(what_arg)
            , m_file(nullptr)
            , m_line(0)
            , m_function(nullptr)
        {}

        exception(const std::string& what_arg, const char* file, int line, const char* function)
            : std::runtime_error(what_arg)
            , m_file(file)
            , m_line(line)
            , m_function(function)
        {}

        exception(const char* what_arg, const char* file, int line, const char* function)
            : std::runtime_error(what_arg)
            , m_file(file)
            , m_line(line)
            , m_function(function)
        {}

        exception(const std::string& what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : std::runtime_error(what_arg)
            , m_file(file)
            , m_line(line)
            , m_function(function)
            , m_inner(std::make_exception_ptr(inner))
        {}

        exception(const char* what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : std::runtime_error(what_arg)
            , m_file(file)
            , m_line(line)
            , m_function(function)
            , m_inner(std::make_exception_ptr(inner))
        {}

        const char* file() const noexcept { return m_file; }
        int line() const noexcept { return m_line; }
        const char* function() const noexcept { return m_function; }
        std::exception_ptr inner_exception() const noexcept { return m_inner; }

    private:
        const char* m_file;
        int m_line;
        const char* m_function;
        std::exception_ptr m_inner;
    };

    class null_pointer_exception : public exception
    {
    public:
        explicit null_pointer_exception(const std::string& what_arg)
            : exception(what_arg)
        {}

        explicit null_pointer_exception(const char* what_arg)
            : exception(what_arg)
        {}

        null_pointer_exception(const std::string& what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        null_pointer_exception(const char* what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        null_pointer_exception(const std::string& what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}

        null_pointer_exception(const char* what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}
    };

    class overflow_exception : public exception
    {
    public:
        explicit overflow_exception(const std::string& what_arg)
            : exception(what_arg)
        {}

        explicit overflow_exception(const char* what_arg)
            : exception(what_arg)
        {}

        overflow_exception(const std::string& what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        overflow_exception(const char* what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        overflow_exception(const std::string& what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}

        overflow_exception(const char* what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}
    };

    class underflow_exception : public exception
    {
    public:
        explicit underflow_exception(const std::string& what_arg)
            : exception(what_arg)
        {}

        explicit underflow_exception(const char* what_arg)
            : exception(what_arg)
        {}

        underflow_exception(const std::string& what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        underflow_exception(const char* what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        underflow_exception(const std::string& what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}

        underflow_exception(const char* what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}
    };

    class invalid_argument_exception : public exception
    {
    public:
        explicit invalid_argument_exception(const std::string& what_arg)
            : exception(what_arg)
        {}

        explicit invalid_argument_exception(const char* what_arg)
            : exception(what_arg)
        {}

        invalid_argument_exception(const std::string& what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        invalid_argument_exception(const char* what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        invalid_argument_exception(const std::string& what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}

        invalid_argument_exception(const char* what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}
    };

    class out_of_range_exception : public exception
    {
    public:
        explicit out_of_range_exception(const std::string& what_arg)
            : exception(what_arg)
        {}

        explicit out_of_range_exception(const char* what_arg)
            : exception(what_arg)
        {}

        out_of_range_exception(const std::string& what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        out_of_range_exception(const char* what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        out_of_range_exception(const std::string& what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}

        out_of_range_exception(const char* what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}
    };

    class io_exception : public exception
    {
    public:
        explicit io_exception(const std::string& what_arg)
            : exception(what_arg)
        {}

        explicit io_exception(const char* what_arg)
            : exception(what_arg)
        {}

        io_exception(const std::string& what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        io_exception(const char* what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        io_exception(const std::string& what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}

        io_exception(const char* what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}
    };

    class timeout_exception : public exception
    {
    public:
        explicit timeout_exception(const std::string& what_arg)
            : exception(what_arg)
        {}

        explicit timeout_exception(const char* what_arg)
            : exception(what_arg)
        {}

        timeout_exception(const std::string& what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        timeout_exception(const char* what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        timeout_exception(const std::string& what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}

        timeout_exception(const char* what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}
    };

    class memory_exception : public exception
    {
    public:
        explicit memory_exception(const std::string& what_arg)
            : exception(what_arg)
        {}

        explicit memory_exception(const char* what_arg)
            : exception(what_arg)
        {}

        memory_exception(const std::string& what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        memory_exception(const char* what_arg, const char* file, int line, const char* function)
            : exception(what_arg, file, line, function)
        {}

        memory_exception(const std::string& what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}

        memory_exception(const char* what_arg, const char* file, int line, const char* function, const std::exception& inner)
            : exception(what_arg, file, line, function, inner)
        {}
    };

    ///////////////////////////////////////////////////////////////////////////////////
    // Exception callback

    using exception_callback = std::function<void(const exception&)>;

    GLM_FUNC_DECL void set_exception_callback(exception_callback callback);
    GLM_FUNC_DECL exception_callback get_exception_callback();

    ///////////////////////////////////////////////////////////////////////////////////
    // Timeout configuration

    struct timeout_config
    {
        std::chrono::milliseconds duration = std::chrono::milliseconds(1000);
        int max_retries = 3;
        std::chrono::milliseconds retry_delay = std::chrono::milliseconds(100);
    };

    GLM_FUNC_DECL void set_default_timeout_config(timeout_config config);
    GLM_FUNC_DECL timeout_config get_default_timeout_config();

    ///////////////////////////////////////////////////////////////////////////////////
    // Logging

    enum class log_level
    {
        DEBUG,
        INFO,
        WARN,
        ERROR,
        FATAL
    };

    using log_callback = std::function<void(log_level level, const std::string& message)>;

    GLM_FUNC_DECL void set_log_callback(log_callback callback);
    GLM_FUNC_DECL log_callback get_log_callback();
    GLM_FUNC_DECL void set_log_level(log_level level);
    GLM_FUNC_DECL log_level get_log_level();

    ///////////////////////////////////////////////////////////////////////////////////
    // Diagnostic

    struct diagnostic_info
    {
        std::string operation;
        std::string parameters;
        std::chrono::nanoseconds duration;
        double precision_loss;
        bool success;
        double cpu_usage;
        size_t memory_usage;
    };

    using diagnostic_callback = std::function<void(const diagnostic_info&)>;

    GLM_FUNC_DECL void set_diagnostic_callback(diagnostic_callback callback);
    GLM_FUNC_DECL diagnostic_callback get_diagnostic_callback();
    GLM_FUNC_DECL void enable_diagnostics(bool enable);
    GLM_FUNC_DECL bool is_diagnostics_enabled();

    ///////////////////////////////////////////////////////////////////////////////////
    // Macros for exception handling

#if GLM_EXCEPTIONS == GLM_ENABLE
#define GLM_THROW(ex) \
    do { \
        glm::exception_callback cb = glm::get_exception_callback(); \
        if (cb) cb(ex); \
        throw ex; \
    } while (false)

#define GLM_THROW_WITH_LOCATION(ex, file, line, function) \
    do { \
        ex = decltype(ex)(ex.what(), file, line, function); \
        glm::exception_callback cb = glm::get_exception_callback(); \
        if (cb) cb(ex); \
        throw ex; \
    } while (false)

#define GLM_THROW_WITH_INNER(ex, inner, file, line, function) \
    do { \
        ex = decltype(ex)(ex.what(), file, line, function, inner); \
        glm::exception_callback cb = glm::get_exception_callback(); \
        if (cb) cb(ex); \
        throw ex; \
    } while (false)

#define GLM_CHECK_NULL(ptr, msg) \
    do { \
        if (!ptr) { \
            glm::null_pointer_exception ex(msg, __FILE__, __LINE__, __FUNCTION__); \
            GLM_THROW(ex); \
        } \
    } while (false)

#define GLM_CHECK_OVERFLOW(cond, msg) \
    do { \
        if (cond) { \
            glm::overflow_exception ex(msg, __FILE__, __LINE__, __FUNCTION__); \
            GLM_THROW(ex); \
        } \
    } while (false)

#define GLM_CHECK_UNDERFLOW(cond, msg) \
    do { \
        if (cond) { \
            glm::underflow_exception ex(msg, __FILE__, __LINE__, __FUNCTION__); \
            GLM_THROW(ex); \
        } \
    } while (false)

#define GLM_CHECK_ARGUMENT(cond, msg) \
    do { \
        if (!(cond)) { \
            glm::invalid_argument_exception ex(msg, __FILE__, __LINE__, __FUNCTION__); \
            GLM_THROW(ex); \
        } \
    } while (false)

#define GLM_CHECK_RANGE(cond, msg) \
    do { \
        if (!(cond)) { \
            glm::out_of_range_exception ex(msg, __FILE__, __LINE__, __FUNCTION__); \
            GLM_THROW(ex); \
        } \
    } while (false)

#define GLM_LOG(level, msg) \
    do { \
        if (glm::get_log_level() <= level) { \
            glm::log_callback cb = glm::get_log_callback(); \
            if (cb) cb(level, msg); \
        } \
    } while (false)

#define GLM_DIAGNOSTIC_START(operation, parameters) \
    do { \
        if (glm::is_diagnostics_enabled()) { \
            auto _glm_diag_start = std::chrono::high_resolution_clock::now(); \
            std::string _glm_diag_operation = operation; \
            std::string _glm_diag_parameters = parameters;

// Forward declarations for system information functions
GLM_FUNC_DECL double get_cpu_usage();
GLM_FUNC_DECL size_t get_memory_usage();

#define GLM_DIAGNOSTIC_END(success, precision_loss) \
            auto _glm_diag_end = std::chrono::high_resolution_clock::now(); \
            auto _glm_diag_duration = std::chrono::duration_cast<std::chrono::nanoseconds>(_glm_diag_end - _glm_diag_start); \
            double _glm_diag_cpu = glm::get_cpu_usage(); \
            size_t _glm_diag_memory = glm::get_memory_usage(); \
            glm::diagnostic_info _glm_diag_info{ \
                _glm_diag_operation, \
                _glm_diag_parameters, \
                _glm_diag_duration, \
                precision_loss, \
                success, \
                _glm_diag_cpu, \
                _glm_diag_memory \
            }; \
            glm::diagnostic_callback cb = glm::get_diagnostic_callback(); \
            if (cb) cb(_glm_diag_info); \
        } \
    } while (false)

#else // GLM_EXCEPTIONS == GLM_DISABLE
#define GLM_THROW(ex) \
    do { \
        assert(false && ex.what()); \
    } while (false)

#define GLM_CHECK_NULL(ptr, msg) \
    do { \
        assert(ptr && msg); \
    } while (false)

#define GLM_CHECK_OVERFLOW(cond, msg) \
    do { \
        assert(!(cond) && msg); \
    } while (false)

#define GLM_CHECK_UNDERFLOW(cond, msg) \
    do { \
        assert(!(cond) && msg); \
    } while (false)

#define GLM_CHECK_ARGUMENT(cond, msg) \
    do { \
        assert(cond && msg); \
    } while (false)

#define GLM_CHECK_RANGE(cond, msg) \
    do { \
        assert(cond && msg); \
    } while (false)

#define GLM_LOG(level, msg) \
    do { \
        (void)level; \
        (void)msg; \
    } while (false)

#define GLM_DIAGNOSTIC_START(operation, parameters) \
    do { \
        (void)operation; \
        (void)parameters; \
    } while (false)

#define GLM_DIAGNOSTIC_END(success, precision_loss) \
    do { \
        (void)success; \
        (void)precision_loss; \
    } while (false)

#endif // GLM_EXCEPTIONS

} // namespace glm

#endif // GLM_EXCEPTION_INCLUDED
