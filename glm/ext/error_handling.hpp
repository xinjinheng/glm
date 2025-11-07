/// @ref ext
/// @file glm/ext/error_handling.hpp

#pragma once

#include <stdexcept>
#include <string>

namespace glm
{
namespace iterators
{
	// Exception thrown when an iterator becomes stale
	class stale_iterator : public std::runtime_error
	{
	public:
		stale_iterator()
			: std::runtime_error("Stale iterator detected")
		{}

		stale_iterator(const std::string& message)
			: std::runtime_error(message)
		{}

		stale_iterator(const char* message)
			: std::runtime_error(message)
		{}
	};

	// Exception thrown when a null pointer is detected
	class null_pointer : public std::runtime_error
	{
	public:
		null_pointer()
			: std::runtime_error("Null pointer detected")
		{}

		null_pointer(const std::string& message)
			: std::runtime_error(message)
		{}

		null_pointer(const char* message)
			: std::runtime_error(message)
		{}
	};

	// Exception thrown when a misaligned pointer is detected
	class misaligned_pointer : public std::runtime_error
	{
	public:
		misaligned_pointer()
			: std::runtime_error("Misaligned pointer detected")
		{}

		misaligned_pointer(const std::string& message)
			: std::runtime_error(message)
		{}

		misaligned_pointer(const char* message)
			: std::runtime_error(message)
		{}
	};

} // namespace iterators
} // namespace glm
