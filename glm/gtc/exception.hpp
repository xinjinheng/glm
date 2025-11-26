/// @ref gtc_exception
/// @file glm/gtc/exception.hpp
///
/// @brief GLM_GTC_exception: Exception handling and diagnostic mechanisms for GLM
///
/// @author Christophe Riccio
/// @date 2024
///
/// @see core (dependence)
/// @see gtc_random (dependence)
///
/// @defgroup gtc_exception GLM_GTC_exception
/// @ingroup gtc
///
/// Include <glm/gtc/exception.hpp> to use the features of this extension.
///
/// This extension adds runtime exception handling and diagnostic mechanisms to GLM,
/// enhancing stability and debuggability in real-world applications.

#pragma once

// Dependencies
#include "../detail/setup.hpp"
#include "../detail/qualifier.hpp"
#include <stdexcept>
#include <functional>
#include <string>
#include <vector>

#if GLM_MESSAGES == GLM_ENABLE && !defined(GLM_EXT_INCLUDED)
#   pragma message("GLM: GLM_GTC_exception extension included")
#endif

namespace glm
{
	/// Exception severity levels
	enum class exception_severity
	{
		DEBUG = 0,
		INFO,
		WARN,
		ERROR,
		FATAL
	};

	/// Exception types
	enum class exception_type
	{
		UNKNOWN = 0,
		NULL_POINTER,
		NUMERIC_OVERFLOW,
		NUMERIC_UNDERFLOW,
		DIVISION_BY_ZERO,
		INVALID_MEMORY_ACCESS,
		IO_TIMEOUT,
		NETWORK_TIMEOUT,
		INVALID_PARAMETER,
		PRECISION_LOSS,
		PERFORMANCE_DEGRADE,
		RESOURCE_NOT_FOUND,
		RESOURCE_LOAD_FAILED,
		EXTENSION_NOT_AVAILABLE
	};

	/// Exception context information
	struct exception_context
	{
		std::string function_name;
		std::string file_name;
		int line_number;
		std::string operation_type;
		std::vector<std::string> parameters;
		std::string call_stack;
	};

	/// Base class for all GLM exceptions
	class GLM_FUNC_DECL exception : public std::runtime_error
	{
	private:
		exception_severity _severity;
		exception_type _type;
		exception_context _context;

	public:
		exception(
			exception_severity severity,
			exception_type type,
			const std::string& message,
			const exception_context& context);

		exception_severity severity() const noexcept;
		exception_type type() const noexcept;
		const exception_context& context() const noexcept;
	};

	/// Callback function type for exception handling
	using exception_callback = std::function<void(const exception&)>;

	/// Set a custom exception callback
	/// @param callback The callback function to be called when an exception occurs
	GLM_FUNC_DECL void set_exception_callback(exception_callback callback);

	/// Get the current exception callback
	/// @return The current exception callback
	GLM_FUNC_DECL exception_callback get_exception_callback();

	/// Reset the exception callback to the default (throw exception)
	GLM_FUNC_DECL void reset_exception_callback();

	/// Exception handling configuration
	struct exception_config
	{
		bool enabled = true;
		exception_severity min_severity = exception_severity::ERROR;
		bool log_to_console = true;
		bool log_to_file = false;
		std::string log_file_path = "glm.log";
		bool enable_diagnostics = false;
		float precision_loss_threshold = 1e-5f;
		float performance_degrade_threshold = 0.5f; // 50% slower than average
	};

	/// Get the current exception configuration
	/// @return The current exception configuration
	GLM_FUNC_DECL exception_config& get_exception_config();

	/// Set the exception configuration
	/// @param config The new exception configuration
	GLM_FUNC_DECL void set_exception_config(const exception_config& config);

	/// Throw an exception or call the callback based on the configuration
	/// @param severity The exception severity
	/// @param type The exception type
	/// @param message The exception message
	/// @param context The exception context
	GLM_FUNC_DECL void throw_exception(
			exception_severity severity,
			exception_type type,
			const std::string& message,
			const exception_context& context);

	/// Helper macro to create an exception context
	#define GLM_EXCEPTION_CONTEXT \
		glm::exception_context{__func__, __FILE__, __LINE__, "", {}}

	/// Helper macro to throw an exception
	#define GLM_THROW(severity, type, message) \
		glm::throw_exception(severity, type, message, GLM_EXCEPTION_CONTEXT)

	/// Helper macro to check for null pointer
	#define GLM_CHECK_NULL(ptr, message) \
		if(ptr == nullptr) \
			GLM_THROW(glm::exception_severity::ERROR, glm::exception_type::NULL_POINTER, message)

	/// Helper macro to check for division by zero
	#define GLM_CHECK_DIVISION_BY_ZERO(denominator, message) \
		if(denominator == 0) \
			GLM_THROW(glm::exception_severity::ERROR, glm::exception_type::DIVISION_BY_ZERO, message)

	/// Helper macro to check for numeric overflow
	#define GLM_CHECK_OVERFLOW(result, message) \
		if(std::isinf(result) || std::isnan(result)) \
			GLM_THROW(glm::exception_severity::ERROR, glm::exception_type::NUMERIC_OVERFLOW, message)
}

#include "exception.inl"