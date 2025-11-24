#include <glm/glm_exception_config.hpp>
#include <glm/exception.hpp>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <memory>
#include <iostream>
#include <filesystem>

namespace glm
{
    // Exception config implementation
    struct exception_config::impl
    {
        exception_mode mode = exception_mode::STRICT;
        bool exception_enabled[static_cast<int>(exception_type::MAX_EXCEPTION_TYPES)] = { true };
        exception_callback callback = nullptr;
        uint32_t default_timeout = 1000;
        uint32_t max_retries = 3;
        uint32_t retry_delay = 100;
        bool logging_enabled = true;
        log_level min_log_level = log_level::INFO;
        std::vector<log_target_ptr> log_targets;
        bool diagnostics_enabled = true;
        uint32_t diagnostic_interval = 1000;
        bool auto_reporting_enabled = false;
        uint32_t auto_reporting_interval = 300;
        std::string auto_report_path = "diagnostics/";

        impl()
        {
            // Enable all exceptions by default
            for (int i = 0; i < static_cast<int>(exception_type::MAX_EXCEPTION_TYPES); ++i)
            {
                exception_enabled[i] = true;
            }

            // Add default console log target
            log_targets.emplace_back(std::make_shared<console_log_target>());
        }
    };

    exception_config::exception_config()
        : pimpl(new impl())
    {}

    exception_config::~exception_config()
    {
        delete pimpl;
    }

    bool exception_config::load_from_file(const std::string& file_path)
    {
        try
        {
            std::ifstream file(file_path);
            if (!file.is_open())
                return false;

            std::string line;
            std::string current_section;

            while (std::getline(file, line))
            {
                // Trim whitespace
                line.erase(0, line.find_first_not_of(" \t"));
                line.erase(line.find_last_not_of(" \t") + 1);

                // Skip empty lines and comments
                if (line.empty() || line[0] == '#' || line[0] == ';')
                    continue;

                // Check for section header
                if (line.front() == '[' && line.back() == ']')
                {
                    current_section = line.substr(1, line.size() - 2);
                    continue;
                }

                // Parse key-value pair
                size_t equals_pos = line.find('=');
                if (equals_pos == std::string::npos)
                    continue;

                std::string key = line.substr(0, equals_pos);
                std::string value = line.substr(equals_pos + 1);

                // Trim whitespace from key and value
                key.erase(0, key.find_first_not_of(" \t"));
                key.erase(key.find_last_not_of(" \t") + 1);
                value.erase(0, value.find_first_not_of(" \t"));
                value.erase(value.find_last_not_of(" \t") + 1);

                // Process key-value pair based on section
                if (current_section == "ExceptionHandling")
                {
                    if (key == "Mode")
                    {
                        if (value == "Strict")
                            pimpl->mode = exception_mode::STRICT;
                        else if (value == "Relaxed")
                            pimpl->mode = exception_mode::RELAXED;
                        else if (value == "Disabled")
                            pimpl->mode = exception_mode::DISABLED;
                    }
                    else if (key == "EnableInvalidArgument")
                        pimpl->exception_enabled[static_cast<int>(exception_type::INVALID_ARGUMENT)] = (value == "true");
                    else if (key == "EnableOutOfRange")
                        pimpl->exception_enabled[static_cast<int>(exception_type::OUT_OF_RANGE)] = (value == "true");
                    else if (key == "EnableRuntimeError")
                        pimpl->exception_enabled[static_cast<int>(exception_type::RUNTIME_ERROR)] = (value == "true");
                    else if (key == "EnableMathError")
                        pimpl->exception_enabled[static_cast<int>(exception_type::MATH_ERROR)] = (value == "true");
                    else if (key == "EnableDivideByZero")
                        pimpl->exception_enabled[static_cast<int>(exception_type::DIVIDE_BY_ZERO)] = (value == "true");
                    else if (key == "EnableOverflow")
                        pimpl->exception_enabled[static_cast<int>(exception_type::OVERFLOW)] = (value == "true");
                    else if (key == "EnableUnderflow")
                        pimpl->exception_enabled[static_cast<int>(exception_type::UNDERFLOW)] = (value == "true");
                    else if (key == "EnableSingularMatrix")
                        pimpl->exception_enabled[static_cast<int>(exception_type::SINGULAR_MATRIX)] = (value == "true");
                    else if (key == "EnableInvalidOperation")
                        pimpl->exception_enabled[static_cast<int>(exception_type::INVALID_OPERATION)] = (value == "true");
                    else if (key == "EnableNotImplemented")
                        pimpl->exception_enabled[static_cast<int>(exception_type::NOT_IMPLEMENTED)] = (value == "true");
                    else if (key == "EnableAssertionFailed")
                        pimpl->exception_enabled[static_cast<int>(exception_type::ASSERTION_FAILED)] = (value == "true");
                    else if (key == "DefaultTimeout")
                        pimpl->default_timeout = static_cast<uint32_t>(std::stoul(value));
                    else if (key == "MaxRetries")
                        pimpl->max_retries = static_cast<uint32_t>(std::stoul(value));
                    else if (key == "RetryDelay")
                        pimpl->retry_delay = static_cast<uint32_t>(std::stoul(value));
                }
                else if (current_section == "Logging")
                {
                    if (key == "Enabled")
                        pimpl->logging_enabled = (value == "true");
                    else if (key == "MinLogLevel")
                    {
                        if (value == "Debug")
                            pimpl->min_log_level = log_level::DEBUG;
                        else if (value == "Info")
                            pimpl->min_log_level = log_level::INFO;
                        else if (value == "Warning")
                            pimpl->min_log_level = log_level::WARNING;
                        else if (value == "Error")
                            pimpl->min_log_level = log_level::ERROR;
                        else if (value == "Fatal")
                            pimpl->min_log_level = log_level::FATAL;
                    }
                    else if (key == "LogTargets")
                    {
                        pimpl->log_targets.clear();
                        std::istringstream targets_stream(value);
                        std::string target;
                        
                        while (std::getline(targets_stream, target, ','))
                        {
                            // Trim whitespace
                            target.erase(0, target.find_first_not_of(" \t"));
                            target.erase(target.find_last_not_of(" \t") + 1);
                            
                            if (target == "Console")
                                pimpl->log_targets.emplace_back(std::make_shared<console_log_target>());
                            else if (target == "File")
                            {
                                // Look for LogFile setting
                                std::string log_file = "glm.log";
                                // We'd need to read ahead or store this for later processing
                                // For simplicity, using default for now
                                pimpl->log_targets.emplace_back(std::make_shared<file_log_target>(log_file));
                            }
                        }
                    }
                }
                else if (current_section == "Diagnostics")
                {
                    if (key == "Enabled")
                        pimpl->diagnostics_enabled = (value == "true");
                    else if (key == "UpdateInterval")
                        pimpl->diagnostic_interval = static_cast<uint32_t>(std::stoul(value));
                    else if (key == "AutoReportingEnabled")
                        pimpl->auto_reporting_enabled = (value == "true");
                    else if (key == "AutoReportingInterval")
                        pimpl->auto_reporting_interval = static_cast<uint32_t>(std::stoul(value));
                    else if (key == "AutoReportPath")
                        pimpl->auto_report_path = value;
                }
            }

            file.close();
            return true;
        }
        catch (const std::exception& e)
        {
            GLM_LOG_ERROR("Failed to load GLM exception configuration: " << e.what());
            return false;
        }
    }

    bool exception_config::save_to_file(const std::string& file_path) const
    {
        try
        {
            std::ofstream file(file_path);
            if (!file.is_open())
                return false;

            // Write header
            file << "# GLM Exception Handling Configuration File\n";
            file << "# This file controls the behavior of GLM's exception handling and diagnostic features\n\n";

            // Write ExceptionHandling section
            file << "[ExceptionHandling]\n";
            file << "Mode = " << (pimpl->mode == exception_mode::STRICT ? "Strict" : 
                          pimpl->mode == exception_mode::RELAXED ? "Relaxed" : "Disabled") << "\n";
            file << "EnableInvalidArgument = " << (pimpl->exception_enabled[static_cast<int>(exception_type::INVALID_ARGUMENT)] ? "true" : "false") << "\n";
            file << "EnableOutOfRange = " << (pimpl->exception_enabled[static_cast<int>(exception_type::OUT_OF_RANGE)] ? "true" : "false") << "\n";
            file << "EnableRuntimeError = " << (pimpl->exception_enabled[static_cast<int>(exception_type::RUNTIME_ERROR)] ? "true" : "false") << "\n";
            file << "EnableMathError = " << (pimpl->exception_enabled[static_cast<int>(exception_type::MATH_ERROR)] ? "true" : "false") << "\n";
            file << "EnableDivideByZero = " << (pimpl->exception_enabled[static_cast<int>(exception_type::DIVIDE_BY_ZERO)] ? "true" : "false") << "\n";
            file << "EnableOverflow = " << (pimpl->exception_enabled[static_cast<int>(exception_type::OVERFLOW)] ? "true" : "false") << "\n";
            file << "EnableUnderflow = " << (pimpl->exception_enabled[static_cast<int>(exception_type::UNDERFLOW)] ? "true" : "false") << "\n";
            file << "EnableSingularMatrix = " << (pimpl->exception_enabled[static_cast<int>(exception_type::SINGULAR_MATRIX)] ? "true" : "false") << "\n";
            file << "EnableInvalidOperation = " << (pimpl->exception_enabled[static_cast<int>(exception_type::INVALID_OPERATION)] ? "true" : "false") << "\n";
            file << "EnableNotImplemented = " << (pimpl->exception_enabled[static_cast<int>(exception_type::NOT_IMPLEMENTED)] ? "true" : "false") << "\n";
            file << "EnableAssertionFailed = " << (pimpl->exception_enabled[static_cast<int>(exception_type::ASSERTION_FAILED)] ? "true" : "false") << "\n";
            file << "DefaultTimeout = " << pimpl->default_timeout << "\n";
            file << "MaxRetries = " << pimpl->max_retries << "\n";
            file << "RetryDelay = " << pimpl->retry_delay << "\n\n";

            // Write Logging section
            file << "[Logging]\n";
            file << "Enabled = " << (pimpl->logging_enabled ? "true" : "false") << "\n";
            file << "MinLogLevel = " << (pimpl->min_log_level == log_level::DEBUG ? "Debug" : 
                           pimpl->min_log_level == log_level::INFO ? "Info" : 
                           pimpl->min_log_level == log_level::WARNING ? "Warning" : 
                           pimpl->min_log_level == log_level::ERROR ? "Error" : "Fatal") << "\n";
            file << "LogTargets = ";
            for (size_t i = 0; i < pimpl->log_targets.size(); ++i)
            {
                if (i > 0)
                    file << ", ";
                // Determine target type (simplified)
                file << "Console";
            }
            file << "\n\n";

            // Write Diagnostics section
            file << "[Diagnostics]\n";
            file << "Enabled = " << (pimpl->diagnostics_enabled ? "true" : "false") << "\n";
            file << "UpdateInterval = " << pimpl->diagnostic_interval << "\n";
            file << "AutoReportingEnabled = " << (pimpl->auto_reporting_enabled ? "true" : "false") << "\n";
            file << "AutoReportingInterval = " << pimpl->auto_reporting_interval << "\n";
            file << "AutoReportPath = " << pimpl->auto_report_path << "\n\n";

            file.close();
            return true;
        }
        catch (const std::exception& e)
        {
            GLM_LOG_ERROR("Failed to save GLM exception configuration: " << e.what());
            return false;
        }
    }

    void exception_config::set_exception_mode(exception_mode mode)
    {
        pimpl->mode = mode;
    }

    exception_mode exception_config::get_exception_mode() const
    {
        return pimpl->mode;
    }

    void exception_config::set_exception_enabled(exception_type exception_type, bool enabled)
    {
        int index = static_cast<int>(exception_type);
        if (index >= 0 && index < static_cast<int>(exception_type::MAX_EXCEPTION_TYPES))
        {
            pimpl->exception_enabled[index] = enabled;
        }
    }

    bool exception_config::is_exception_enabled(exception_type exception_type) const
    {
        int index = static_cast<int>(exception_type);
        if (index >= 0 && index < static_cast<int>(exception_type::MAX_EXCEPTION_TYPES))
        {
            return pimpl->exception_enabled[index];
        }
        return false;
    }

    void exception_config::set_exception_callback(exception_callback callback)
    {
        pimpl->callback = callback;
    }

    exception_callback exception_config::get_exception_callback() const
    {
        return pimpl->callback;
    }

    void exception_config::set_default_timeout(uint32_t timeout_ms)
    {
        pimpl->default_timeout = timeout_ms;
    }

    uint32_t exception_config::get_default_timeout() const
    {
        return pimpl->default_timeout;
    }

    void exception_config::set_max_retries(uint32_t max_retries)
    {
        pimpl->max_retries = max_retries;
    }

    uint32_t exception_config::get_max_retries() const
    {
        return pimpl->max_retries;
    }

    void exception_config::set_retry_delay(uint32_t delay_ms)
    {
        pimpl->retry_delay = delay_ms;
    }

    uint32_t exception_config::get_retry_delay() const
    {
        return pimpl->retry_delay;
    }

    void exception_config::set_logging_enabled(bool enabled)
    {
        pimpl->logging_enabled = enabled;
    }

    bool exception_config::is_logging_enabled() const
    {
        return pimpl->logging_enabled;
    }

    void exception_config::set_min_log_level(log_level level)
    {
        pimpl->min_log_level = level;
    }

    log_level exception_config::get_min_log_level() const
    {
        return pimpl->min_log_level;
    }

    void exception_config::add_log_target(log_target_ptr target)
    {
        if (target)
        {
            pimpl->log_targets.push_back(target);
        }
    }

    void exception_config::remove_log_target(log_target_ptr target)
    {
        auto it = std::find(pimpl->log_targets.begin(), pimpl->log_targets.end(), target);
        if (it != pimpl->log_targets.end())
        {
            pimpl->log_targets.erase(it);
        }
    }

    std::vector<log_target_ptr> exception_config::get_log_targets() const
    {
        return pimpl->log_targets;
    }

    void exception_config::set_diagnostics_enabled(bool enabled)
    {
        pimpl->diagnostics_enabled = enabled;
    }

    bool exception_config::is_diagnostics_enabled() const
    {
        return pimpl->diagnostics_enabled;
    }

    void exception_config::set_diagnostic_interval(uint32_t interval_ms)
    {
        pimpl->diagnostic_interval = interval_ms;
    }

    uint32_t exception_config::get_diagnostic_interval() const
    {
        return pimpl->diagnostic_interval;
    }

    void exception_config::set_auto_reporting_enabled(bool enabled)
    {
        pimpl->auto_reporting_enabled = enabled;
    }

    bool exception_config::is_auto_reporting_enabled() const
    {
        return pimpl->auto_reporting_enabled;
    }

    void exception_config::set_auto_reporting_interval(uint32_t interval_seconds)
    {
        pimpl->auto_reporting_interval = interval_seconds;
    }

    uint32_t exception_config::get_auto_reporting_interval() const
    {
        return pimpl->auto_reporting_interval;
    }

    void exception_config::set_auto_report_path(const std::string& path)
    {
        pimpl->auto_report_path = path;
    }

    std::string exception_config::get_auto_report_path() const
    {
        return pimpl->auto_report_path;
    }

    void exception_config::load_defaults()
    {
        delete pimpl;
        pimpl = new impl();
    }

    bool exception_config::validate() const
    {
        // Check for valid auto-report path
        if (pimpl->auto_reporting_enabled && !pimpl->auto_report_path.empty())
        {
            try
            {
                std::filesystem::path path(pimpl->auto_report_path);
                if (!std::filesystem::exists(path))
                {
                    // Try to create the directory
                    if (!std::filesystem::create_directories(path))
                    {
                        GLM_LOG_ERROR("Failed to create auto-report directory: " << pimpl->auto_report_path);
                        return false;
                    }
                }
            }
            catch (const std::exception& e)
            {
                GLM_LOG_ERROR("Invalid auto-report path: " << e.what());
                return false;
            }
        }

        // Check for valid timeout values
        if (pimpl->default_timeout == 0)
        {
            GLM_LOG_WARNING("Default timeout is set to 0, which means no timeout");
        }

        // Check for valid retry values
        if (pimpl->max_retries > 10)
        {
            GLM_LOG_WARNING("Max retries is set to a high value (" << pimpl->max_retries << "), which may impact performance");
        }

        return true;
    }

    // Exception config manager implementation
    exception_config_manager* exception_config_manager::instance = nullptr;

    exception_config_manager::exception_config_manager()
    {}

    exception_config_manager::~exception_config_manager()
    {}

    exception_config& exception_config_manager::get_instance()
    {
        static exception_config_manager local_instance;
        if (!instance)
        {
            instance = &local_instance;
        }
        return instance->config;
    }

    bool exception_config_manager::initialize(const std::string& config_path)
    {
        if (is_initialized())
            return true;

        // Create instance
        get_instance();

        // Load configuration from file if provided
        if (!config_path.empty())
        {
            if (!instance->config.load_from_file(config_path))
            {
                GLM_LOG_WARNING("Failed to load configuration from file, using defaults");
                instance->config.load_defaults();
            }
        }

        // Validate configuration
        return instance->config.validate();
    }

    void exception_config_manager::shutdown()
    {
        if (instance)
        {
            // Save configuration if needed
            // For simplicity, we're not saving automatically
            instance = nullptr;
        }
    }

    bool exception_config_manager::is_initialized()
    {
        return instance != nullptr;
    }
}

// Example usage in GLM functions:
// When an exception should be thrown:
// if (GLM_EXCEPTION_CONFIG.get_exception_mode() != exception_mode::DISABLED &&
//     GLM_EXCEPTION_CONFIG.is_exception_enabled(exception_type::SINGULAR_MATRIX))
// {
//     throw singular_matrix_exception("Matrix is singular and cannot be inverted");
// }
// else
// {
//     // Handle error in relaxed mode
//     GLM_LOG_ERROR("Matrix is singular and cannot be inverted");
//     return identity matrix;
// }