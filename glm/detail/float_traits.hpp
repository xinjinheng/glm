/// @ref detail
/// @file glm/detail/float_traits.hpp

#pragma once

#include <cmath>
#include <limits>
#include "setup.hpp"

namespace glm
{
namespace detail
{
	// Floating point traits with validation
	template<typename T>
	struct float_traits
	{
		static const bool is_float = false;
	};

	template<>
	struct float_traits<float>
	{
		static const bool is_float = true;

		static GLM_FUNC_QUALIFIER bool is_nan(float x)
		{
#if defined(__cpp_lib_isnan)
			return std::isnan(x);
#else
			return x != x;
#endif
		}

		static GLM_FUNC_QUALIFIER bool is_inf(float x)
		{
#if defined(__cpp_lib_isinf)
			return std::isinf(x);
#else
			return std::abs(x) > std::numeric_limits<float>::max();
#endif
		}

		static GLM_FUNC_QUALIFIER bool is_valid(float x)
		{
			return !is_nan(x) && !is_inf(x);
		}

		static GLM_FUNC_QUALIFIER void check_valid(float x, const char* message = "Invalid floating point value detected")
		{
#ifdef GLM_FORCE_DEBUG
			if (!is_valid(x))
			{
				assert(false && message);
#ifdef GLM_FORCE_MESSAGES
				std::cerr << "GLM ERROR: " << message << " (value: " << x << ")" << std::endl;
#endif
			}
#endif
		}
	};

	template<>
	struct float_traits<double>
	{
		static const bool is_float = true;

		static GLM_FUNC_QUALIFIER bool is_nan(double x)
		{
#if defined(__cpp_lib_isnan)
			return std::isnan(x);
#else
			return x != x;
#endif
		}

		static GLM_FUNC_QUALIFIER bool is_inf(double x)
		{
#if defined(__cpp_lib_isinf)
			return std::isinf(x);
#else
			return std::abs(x) > std::numeric_limits<double>::max();
#endif
		}

		static GLM_FUNC_QUALIFIER bool is_valid(double x)
		{
			return !is_nan(x) && !is_inf(x);
		}

		static GLM_FUNC_QUALIFIER void check_valid(double x, const char* message = "Invalid floating point value detected")
		{
#ifdef GLM_FORCE_DEBUG
			if (!is_valid(x))
			{
				assert(false && message);
#ifdef GLM_FORCE_MESSAGES
				std::cerr << "GLM ERROR: " << message << " (value: " << x << ")" << std::endl;
#endif
			}
#endif
		}
	};

	// Vector validation functions
	template<length_t L, typename T, qualifier Q>
	GLM_FUNC_QUALIFIER void check_valid(const vec<L, T, Q>& v, const char* message = "Invalid vector value detected")
	{
		for (length_t i = 0; i < L; ++i)
			float_traits<T>::check_valid(v[i], message);
	}

	template<length_t C, length_t R, typename T, qualifier Q>
	GLM_FUNC_QUALIFIER void check_valid(const mat<C, R, T, Q>& m, const char* message = "Invalid matrix value detected")
	{
		for (length_t i = 0; i < C; ++i)
		{
			for (length_t j = 0; j < R; ++j)
			{
				float_traits<T>::check_valid(m[i][j], message);
			}
		}
	}

} // namespace detail
} // namespace glm
