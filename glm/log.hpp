#pragma once

#include "exception.hpp"
#include <string>
#include <fstream>
#include <mutex>
#include <chrono>
#include <ctime>

namespace glm
{
    /// @defgroup log Logging system
    /// @brief Logging functionality for error reporting and diagnostics
    /// @ingroup core

    /// @addtogroup log
    /// @{

    /// Log level
    enum class log_level
    {
        debug,      ///< Debug information
        info,       ///< Informational message
        warn,       ///< Warning message
        error,      ///< Error message
        fatal       ///< Fatal error message
    };

    /// Log output target
    enum class log_target
    {
        console,    ///< Output to console
        file,       ///< Output to file
        both        ///< Output to both console and file
    };

    /// Log configuration
    struct log_config
    {
        log_level level;                ///< Minimum log level to output
        log_target target;              ///< Log output target
        std::string file_path;          ///< Log file path (if target includes file)
        bool enable_rotation;           ///< Enable log file rotation
        size_t max_file_size;           ///< Maximum log file size in bytes (before rotation)
        int max_backup_files;           ///< Maximum number of backup files to keep
        bool include_timestamp;         ///< Include timestamp in log messages
        bool include_severity;          ///< Include severity level in log messages
        bool include_source_location;   ///< Include source location in log messages

        log_config()
            : level(log_level::info)
            , target(log_target::console)
            , file_path("glm.log")
            , enable_rotation(false)
            , max_file_size(10 * 1024 * 1024) // 10 MB
            , max_backup_files(5)
            , include_timestamp(true)
            , include_severity(true)
            , include_source_location(false)
        {}
    };

    /// Log entry
    struct log_entry
    {
        log_level level;
        std::string message;
        std::string function_name;
        std::string file_name;
        int line_number;
        std::chrono::system_clock::time_point timestamp;

        log_entry(log_level lvl,
                  const std::string& msg,
                  const std::string& func = "",
                  const std::string& file = "",
                  int line = 0)
            : level(lvl)
            , message(msg)
            , function_name(func)
            , file_name(file)
            , line_number(line)
            , timestamp(std::chrono::system_clock::now())
        {}
    };

    /// Log formatter interface
    class GLM_FUNC_DECL log_formatter
    {
    public:
        virtual ~log_formatter() = default;
        virtual std::string format(const log_entry& entry) const = 0;
    };

    /// Default log formatter
    class GLM_FUNC_DECL default_log_formatter : public log_formatter
    {
    public:
        std::string format(const log_entry& entry) const override;

    private:
        std::string level_to_string(log_level level) const;
        std::string format_timestamp(const std::chrono::system_clock::time_point& timestamp) const;
    };

    /// Log system singleton
    class GLM_FUNC_DECL log_system
    {
    public:
        /// Get the singleton instance
        static log_system& instance();

        /// Initialize the log system
        void initialize(const log_config& config = log_config());

        /// Shutdown the log system
        void shutdown();

        /// Log a message
        void log(log_level level,
                 const std::string& message,
                 const std::string& function_name = "",
                 const std::string& file_name = "",
                 int line_number = 0);

        /// Log an exception
        void log(const exception& e);

        /// Set the log formatter
        void set_formatter(std::unique_ptr<log_formatter> formatter);

        /// Get the current log configuration
        const log_config& config() const noexcept;

    private:
        log_system();
        ~log_system();

        log_system(const log_system&) = delete;
        log_system& operator=(const log_system&) = delete;

        void rotate_log_file();
        void write_log(const std::string& formatted_message);

        log_config m_config;
        std::unique_ptr<log_formatter> m_formatter;
        std::ofstream m_log_file;
        std::mutex m_log_mutex;
        bool m_initialized;
    };

    /// @}

    /// @defgroup log_macros Log macros
    /// @brief Macros for logging
    /// @ingroup log

    /// @addtogroup log_macros
    /// @{

    /// Log a debug message
    #define GLM_LOG_DEBUG(message) \
        do \
        { \
            glm::log_system::instance().log( \
                glm::log_level::debug, \
                message, \
                __FUNCTION__, \
                __FILE__, \
                __LINE__); \
        } while (false)

    /// Log an informational message
    #define GLM_LOG_INFO(message) \
        do \
        { \
            glm::log_system::instance().log( \
                glm::log_level::info, \
                message, \
                __FUNCTION__, \
                __FILE__, \
                __LINE__); \
        } while (false)

    /// Log a warning message
    #define GLM_LOG_WARN(message) \
        do \
        { \
            glm::log_system::instance().log( \
                glm::log_level::warn, \
                message, \
                __FUNCTION__, \
                __FILE__, \
                __LINE__); \
        } while (false)

    /// Log an error message
    #define GLM_LOG_ERROR(message) \
        do \
        { \
            glm::log_system::instance().log( \
                glm::log_level::error, \
                message, \
                __FUNCTION__, \
                __FILE__, \
                __LINE__); \
        } while (false)

    /// Log a fatal error message
    #define GLM_LOG_FATAL(message) \
        do \
        { \
            glm::log_system::instance().log( \
                glm::log_level::fatal, \
                message, \
                __FUNCTION__, \
                __FILE__, \
                __LINE__); \
        } while (false)

    /// Log an exception
    #define GLM_LOG_EXCEPTION(e) \
        do \
        { \
            glm::log_system::instance().log(e); \
        } while (false)

    /// @}
} // namespace glm