#include "../log.hpp"
#include <iostream>
#include <filesystem>
#include <sstream>
#include <iomanip>

namespace glm
{
    namespace detail
    {
        // Helper function to get the file size
        size_t get_file_size(const std::string& file_path)
        {
            try
            {
                return std::filesystem::file_size(file_path);
            }
            catch (const std::exception&)
            {
                return 0;
            }
        }

        // Helper function to rename a file with a backup number
        void rename_backup_file(const std::string& original_path, int backup_number)
        {
            std::string backup_path = original_path + "." + std::to_string(backup_number);
            std::filesystem::rename(original_path, backup_path);
        }
    }

    // Default log formatter implementation
    std::string default_log_formatter::format(const log_entry& entry) const
    {
        std::ostringstream oss;

        if (entry.file_name.empty() && entry.function_name.empty() && entry.line_number == 0)
        {
            // Simple format for messages without source location
            if (entry.level != log_level::info)
                oss << "[" << level_to_string(entry.level) << "] ";
            oss << entry.message;
        }
        else
        {
            // Detailed format with source location
            if (entry.level != log_level::info)
                oss << "[" << level_to_string(entry.level) << "] ";
            
            oss << entry.message;
            
            if (!entry.function_name.empty())
                oss << " (" << entry.function_name << ")";
            
            if (!entry.file_name.empty() && entry.line_number > 0)
            {
                std::filesystem::path path(entry.file_name);
                oss << " at " << path.filename().string() << ":" << entry.line_number;
            }
        }

        return oss.str();
    }

    std::string default_log_formatter::level_to_string(log_level level) const
    {
        switch (level)
        {
        case log_level::debug:
            return "DEBUG";
        case log_level::info:
            return "INFO";
        case log_level::warn:
            return "WARN";
        case log_level::error:
            return "ERROR";
        case log_level::fatal:
            return "FATAL";
        default:
            return "UNKNOWN";
        }
    }

    std::string default_log_formatter::format_timestamp(const std::chrono::system_clock::time_point& timestamp) const
    {
        std::time_t time = std::chrono::system_clock::to_time_t(timestamp);
        std::tm tm = *std::localtime(&time);
        
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
        
        return oss.str();
    }

    // Log system implementation
    log_system::log_system()
        : m_formatter(std::make_unique<default_log_formatter>())
        , m_initialized(false)
    {}

    log_system::~log_system()
    {
        shutdown();
    }

    log_system& log_system::instance()
    {
        static log_system instance;
        return instance;
    }

    void log_system::initialize(const log_config& config)
    {
        std::lock_guard<std::mutex> lock(m_log_mutex);
        
        if (m_initialized)
            return;
        
        m_config = config;
        
        if (m_config.target == log_target::file || m_config.target == log_target::both)
        {
            // Open the log file in append mode
            m_log_file.open(m_config.file_path, std::ios::out | std::ios::app);
            
            if (!m_log_file.is_open())
            {
                // If we can't open the log file, fall back to console only
                m_config.target = log_target::console;
                std::cerr << "GLM: Failed to open log file: " << m_config.file_path << std::endl;
            }
        }
        
        m_initialized = true;
    }

    void log_system::shutdown()
    {
        std::lock_guard<std::mutex> lock(m_log_mutex);
        
        if (!m_initialized)
            return;
        
        if (m_log_file.is_open())
            m_log_file.close();
        
        m_initialized = false;
    }

    void log_system::log(log_level level,
                        const std::string& message,
                        const std::string& function_name,
                        const std::string& file_name,
                        int line_number)
    {
        std::lock_guard<std::mutex> lock(m_log_mutex);
        
        if (!m_initialized || level < m_config.level)
            return;
        
        log_entry entry(level, message, function_name, file_name, line_number);
        std::string formatted = m_formatter->format(entry);
        
        write_log(formatted);
    }

    void log_system::log(const exception& e)
    {
        std::lock_guard<std::mutex> lock(m_log_mutex);
        
        if (!m_initialized)
            return;
        
        log_level level;
        switch (e.severity())
        {
        case exception_severity::debug:
            level = log_level::debug;
            break;
        case exception_severity::info:
            level = log_level::info;
            break;
        case exception_severity::warn:
            level = log_level::warn;
            break;
        case exception_severity::error:
            level = log_level::error;
            break;
        case exception_severity::fatal:
            level = log_level::fatal;
            break;
        default:
            level = log_level::error;
            break;
        }
        
        const exception_context& context = e.context();
        log_entry entry(level, e.what(), context.function_name, context.file_name, context.line_number);
        std::string formatted = m_formatter->format(entry);
        
        write_log(formatted);
    }

    void log_system::set_formatter(std::unique_ptr<log_formatter> formatter)
    {
        std::lock_guard<std::mutex> lock(m_log_mutex);
        
        if (formatter)
            m_formatter = std::move(formatter);
    }

    const log_config& log_system::config() const noexcept
    {
        return m_config;
    }

    void log_system::rotate_log_file()
    {
        if (!m_log_file.is_open())
            return;
        
        m_log_file.close();
        
        // Rotate existing backup files
        for (int i = m_config.max_backup_files - 1; i >= 1; --i)
        {
            std::string backup_path = m_config.file_path + "." + std::to_string(i);
            if (std::filesystem::exists(backup_path))
            {
                if (i == m_config.max_backup_files - 1)
                {
                    // Remove the oldest backup file
                    std::filesystem::remove(backup_path);
                }
                else
                {
                    // Rename to next backup number
                    rename_backup_file(backup_path, i + 1);
                }
            }
        }
        
        // Rename current log file to backup 1
        if (std::filesystem::exists(m_config.file_path))
        {
            rename_backup_file(m_config.file_path, 1);
        }
        
        // Reopen the log file
        m_log_file.open(m_config.file_path, std::ios::out | std::ios::app);
    }

    void log_system::write_log(const std::string& formatted_message)
    {
        if (m_config.target == log_target::console || m_config.target == log_target::both)
        {
            // Determine which stream to use based on log level
            if (m_config.level <= log_level::warn)
                std::cout << formatted_message << std::endl;
            else
                std::cerr << formatted_message << std::endl;
        }
        
        if (m_config.target == log_target::file || m_config.target == log_target::both)
        {
            if (m_log_file.is_open())
            {
                // Check if we need to rotate the log file
                if (m_config.enable_rotation)
                {
                    size_t file_size = detail::get_file_size(m_config.file_path);
                    if (file_size >= m_config.max_file_size)
                    {
                        rotate_log_file();
                    }
                }
                
                m_log_file << formatted_message << std::endl;
                m_log_file.flush();
            }
        }
    }
} // namespace glm