#pragma once

#include <string>
#include <vector>
#include <glm/exception.hpp>

namespace glm
{
    /**
     * @brief Configuration class for GLM exception handling and diagnostics
     * @ingroup exception
     *
     * This class allows users to configure the behavior of GLM's exception handling
     * and diagnostic features without modifying the source code. Configuration can
     * be loaded from a file or set programmatically.
     */
    class GLM_API exception_config
    {
    public:
        /**
         * @brief Constructor
         */
        exception_config();

        /**
         * @brief Destructor
         */
        ~exception_config();

        /**
         * @brief Load configuration from a file
         * @param file_path Path to the configuration file
         * @return true if loaded successfully, false otherwise
         */
        bool load_from_file(const std::string& file_path);

        /**
         * @brief Save configuration to a file
         * @param file_path Path to the configuration file
         * @return true if saved successfully, false otherwise
         */
        bool save_to_file(const std::string& file_path) const;

        /**
         * @brief Set exception handling mode
         * @param mode Exception handling mode
         */
        void set_exception_mode(exception_mode mode);

        /**
         * @brief Get exception handling mode
         * @return Exception handling mode
         */
        exception_mode get_exception_mode() const;

        /**
         * @brief Enable or disable specific exception types
         * @param exception_type Type of exception to enable/disable
         * @param enabled true to enable, false to disable
         */
        void set_exception_enabled(exception_type exception_type, bool enabled);

        /**
         * @brief Check if a specific exception type is enabled
         * @param exception_type Type of exception to check
         * @return true if enabled, false otherwise
         */
        bool is_exception_enabled(exception_type exception_type) const;

        /**
         * @brief Set the global exception callback
         * @param callback Exception callback function
         */
        void set_exception_callback(exception_callback callback);

        /**
         * @brief Get the global exception callback
         * @return Exception callback function
         */
        exception_callback get_exception_callback() const;

        /**
         * @brief Set default timeout for operations
         * @param timeout_ms Default timeout in milliseconds
         */
        void set_default_timeout(uint32_t timeout_ms);

        /**
         * @brief Get default timeout for operations
         * @return Default timeout in milliseconds
         */
        uint32_t get_default_timeout() const;

        /**
         * @brief Set the maximum number of retry attempts
         * @param max_retries Maximum number of retry attempts
         */
        void set_max_retries(uint32_t max_retries);

        /**
         * @brief Get the maximum number of retry attempts
         * @return Maximum number of retry attempts
         */
        uint32_t get_max_retries() const;

        /**
         * @brief Set retry delay in milliseconds
         * @param delay_ms Retry delay in milliseconds
         */
        void set_retry_delay(uint32_t delay_ms);

        /**
         * @brief Get retry delay in milliseconds
         * @return Retry delay in milliseconds
         */
        uint32_t get_retry_delay() const;

        /**
         * @brief Enable or disable logging
         * @param enabled true to enable logging, false to disable
         */
        void set_logging_enabled(bool enabled);

        /**
         * @brief Check if logging is enabled
         * @return true if logging is enabled, false otherwise
         */
        bool is_logging_enabled() const;

        /**
         * @brief Set minimum log level
         * @param level Minimum log level to record
         */
        void set_min_log_level(log_level level);

        /**
         * @brief Get minimum log level
         * @return Minimum log level
         */
        log_level get_min_log_level() const;

        /**
         * @brief Add a log output target
         * @param target Log output target
         */
        void add_log_target(log_target_ptr target);

        /**
         * @brief Remove a log output target
         * @param target Log output target
         */
        void remove_log_target(log_target_ptr target);

        /**
         * @brief Get all log output targets
         * @return Vector of log output targets
         */
        std::vector<log_target_ptr> get_log_targets() const;

        /**
         * @brief Enable or disable diagnostic metrics
         * @param enabled true to enable diagnostics, false to disable
         */
        void set_diagnostics_enabled(bool enabled);

        /**
         * @brief Check if diagnostic metrics are enabled
         * @return true if diagnostics are enabled, false otherwise
         */
        bool is_diagnostics_enabled() const;

        /**
         * @brief Set diagnostic update interval in milliseconds
         * @param interval_ms Update interval in milliseconds
         */
        void set_diagnostic_interval(uint32_t interval_ms);

        /**
         * @brief Get diagnostic update interval in milliseconds
         * @return Update interval in milliseconds
         */
        uint32_t get_diagnostic_interval() const;

        /**
         * @brief Enable or disable automatic diagnostic reporting
         * @param enabled true to enable automatic reporting, false to disable
         */
        void set_auto_reporting_enabled(bool enabled);

        /**
         * @brief Check if automatic diagnostic reporting is enabled
         * @return true if automatic reporting is enabled, false otherwise
         */
        bool is_auto_reporting_enabled() const;

        /**
         * @brief Set automatic reporting interval in seconds
         * @param interval_seconds Reporting interval in seconds
         */
        void set_auto_reporting_interval(uint32_t interval_seconds);

        /**
         * @brief Get automatic reporting interval in seconds
         * @return Reporting interval in seconds
         */
        uint32_t get_auto_reporting_interval() const;

        /**
         * @brief Set the path for automatic diagnostic reports
         * @param path Path to save diagnostic reports
         */
        void set_auto_report_path(const std::string& path);

        /**
         * @brief Get the path for automatic diagnostic reports
         * @return Path to save diagnostic reports
         */
        std::string get_auto_report_path() const;

        /**
         * @brief Load default configuration
         */
        void load_defaults();

        /**
         * @brief Validate configuration
         * @return true if configuration is valid, false otherwise
         */
        bool validate() const;

    private:
        struct impl;
        impl* pimpl;
    };

    /**
     * @brief Global exception configuration manager
     * @ingroup exception
     *
     * This class provides access to the global exception configuration singleton.
     */
    class GLM_API exception_config_manager
    {
    public:
        /**
         * @brief Get the global configuration instance
         * @return Reference to the global configuration
         */
        static exception_config& get_instance();

        /**
         * @brief Initialize the configuration manager
         * @param config_path Path to configuration file (optional)
         * @return true if initialized successfully, false otherwise
         */
        static bool initialize(const std::string& config_path = "");

        /**
         * @brief Shutdown the configuration manager
         */
        static void shutdown();

        /**
         * @brief Check if the configuration manager is initialized
         * @return true if initialized, false otherwise
         */
        static bool is_initialized();

    private:
        exception_config_manager();
        ~exception_config_manager();

        static exception_config_manager* instance;
        exception_config config;
    };

    /**
     * @brief Macro to access the global exception configuration
     */
    #define GLM_EXCEPTION_CONFIG glm::exception_config_manager::get_instance()
}

// Example configuration file format (glm_exception_config.ini):
// [ExceptionHandling]
// Mode = Strict
// EnableInvalidArgument = true
// EnableOutOfRange = true
// EnableRuntimeError = true
// EnableMathError = true
// EnableDivideByZero = true
// EnableOverflow = true
// EnableUnderflow = true
// EnableSingularMatrix = true
// EnableInvalidOperation = true
// EnableNotImplemented = true
// EnableAssertionFailed = true
// DefaultTimeout = 1000
// MaxRetries = 3
// RetryDelay = 100
// 
// [Logging]
// Enabled = true
// MinLogLevel = Info
// LogTargets = Console, File
// LogFile = glm.log
// LogFormat = %timestamp% %level% %message%
// 
// [Diagnostics]
// Enabled = true
// UpdateInterval = 1000
// AutoReportingEnabled = true
// AutoReportingInterval = 300
// AutoReportPath = diagnostics/
// 
// [Performance]
// EnableProfiling = false
// ProfilingSampleRate = 1000
// MaxProfilingData = 10000

// Example usage:
// int main()
// {
//     // Initialize configuration from file
//     if (!glm::exception_config_manager::initialize("glm_exception_config.ini"))
//     {
//         std::cerr << "Failed to initialize GLM exception configuration" << std::endl;
//         return 1;
//     }
//     
//     // Access configuration
//     auto& config = GLM_EXCEPTION_CONFIG;
//     config.set_min_log_level(glm::log_level::DEBUG);
//     
//     // Use GLM functions
//     try
//     {
//         glm::mat4 m = glm::mat4(0.0f); // Singular matrix
//         glm::mat4 inv = glm::inverse(m);
//     }
//     catch (const glm::exception& e)
//     {
//         GLM_LOG_ERROR("Exception caught: " << e.what());
//     }
//     
//     // Shutdown configuration manager
//     glm::exception_config_manager::shutdown();
//     
//     return 0;
// }