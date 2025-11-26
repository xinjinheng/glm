/// @ref gtc_exception
/// @file glm/gtc/exception.inl

#include "exception.hpp"
#include <iostream>
#include <fstream>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <mutex>

namespace glm
{
	namespace detail
	{
		static exception_callback s_exception_callback;
		static exception_config s_exception_config;
		static std::mutex s_log_mutex;

		static std::string severity_to_string(exception_severity severity)
		{
			switch(severity)
			{
				case exception_severity::DEBUG:
					return "DEBUG";
				case exception_severity::INFO:
					return "INFO";
				case exception_severity::WARN:
					return "WARN";
				case exception_severity::ERROR:
					return "ERROR";
				case exception_severity::FATAL:
					return "FATAL";
				default:
					return "UNKNOWN";
			}
		}

		static std::string type_to_string(exception_type type)
		{
			switch(type)
			{
				case exception_type::UNKNOWN:
					return "UNKNOWN";
				case exception_type::NULL_POINTER:
					return "NULL_POINTER";
				case exception_type::NUMERIC_OVERFLOW:
					return "NUMERIC_OVERFLOW";
				case exception_type::NUMERIC_UNDERFLOW:
					return "NUMERIC_UNDERFLOW";
				case exception_type::DIVISION_BY_ZERO:
					return "DIVISION_BY_ZERO";
				case exception_type::INVALID_MEMORY_ACCESS:
					return "INVALID_MEMORY_ACCESS";
				case exception_type::IO_TIMEOUT:
					return "IO_TIMEOUT";
				case exception_type::NETWORK_TIMEOUT:
					return "NETWORK_TIMEOUT";
				case exception_type::INVALID_PARAMETER:
					return "INVALID_PARAMETER";
				case exception_type::PRECISION_LOSS:
					return "PRECISION_LOSS";
				case exception_type::PERFORMANCE_DEGRADE:
					return "PERFORMANCE_DEGRADE";
				case exception_type::RESOURCE_NOT_FOUND:
					return "RESOURCE_NOT_FOUND";
				case exception_type::RESOURCE_LOAD_FAILED:
					return "RESOURCE_LOAD_FAILED";
				case exception_type::EXTENSION_NOT_AVAILABLE:
					return "EXTENSION_NOT_AVAILABLE";
				default:
					return "UNKNOWN";
			}
		}

		static std::string get_current_time()
		{
			auto now = std::chrono::system_clock::now();
			auto in_time_t = std::chrono::system_clock::to_time_t(now);
			
			std::stringstream ss;
			ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %X");
			return ss.str();
		}

		static void log_exception(const exception& e)
		{
			std::lock_guard<std::mutex> lock(s_log_mutex);
			
			std::stringstream ss;
			ss << "[" << get_current_time() << "] [" << severity_to_string(e.severity()) << "] [" << type_to_string(e.type()) << "] ";
			ss << e.what() << std::endl;
			ss << "  Function: " << e.context().function_name << std::endl;
			ss << "  File: " << e.context().file_name << ":" << e.context().line_number << std::endl;
			
			if(!e.context().operation_type.empty())
				ss << "  Operation: " << e.context().operation_type << std::endl;
			
			if(!e.context().parameters.empty())
			{
				ss << "  Parameters: ";
				for(size_t i = 0; i < e.context().parameters.size(); ++i)
				{
					if(i > 0)
						ss << ", ";
					ss << e.context().parameters[i];
				}
				ss << std::endl;
			}
			
			if(!e.context().call_stack.empty())
				ss << "  Call Stack: " << e.context().call_stack << std::endl;
			
			ss << std::endl;
			
			// Log to console
			if(s_exception_config.log_to_console)
			{
				if(e.severity() >= exception_severity::ERROR)
					std::cerr << ss.str();
				else
					std::cout << ss.str();
			}
			
			// Log to file
			if(s_exception_config.log_to_file)
			{
				std::ofstream file(s_exception_config.log_file_path, std::ios::app);
				if(file.is_open())
				{
					file << ss.str();
					file.close();
				}
			}
		}
	}

	exception::exception(
		exception_severity severity,
		exception_type type,
		const std::string& message,
		const exception_context& context)
		: std::runtime_error(message)
		, _severity(severity)
		, _type(type)
		, _context(context)
	{}

	exception_severity exception::severity() const noexcept
	{
		return _severity;
	}

	exception_type exception::type() const noexcept
	{
		return _type;
	}

	const exception_context& exception::context() const noexcept
	{
		return _context;
	}

	void set_exception_callback(exception_callback callback)
	{
		detail::s_exception_callback = std::move(callback);
	}

	exception_callback get_exception_callback()
	{
		return detail::s_exception_callback;
	}

	void reset_exception_callback()
	{
		detail::s_exception_callback = nullptr;
	}

	exception_config& get_exception_config()
	{
		return detail::s_exception_config;
	}

	void set_exception_config(const exception_config& config)
	{
		detail::s_exception_config = config;
	}

	void throw_exception(
		exception_severity severity,
		exception_type type,
		const std::string& message,
		const exception_context& context)
	{
		if(!detail::s_exception_config.enabled || severity < detail::s_exception_config.min_severity)
			return;
		
		exception e(severity, type, message, context);
		
		// Log the exception
		detail::log_exception(e);
		
		// Call custom callback if set
		if(detail::s_exception_callback)
		{
			detail::s_exception_callback(e);
		}
		else if(severity >= exception_severity::ERROR)
		{
			// Default behavior: throw the exception
			throw e;
		}
	}
}