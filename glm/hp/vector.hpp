/// @ref hp
/// @file glm/hp/vector.hpp

#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/type_precision.hpp>

namespace glm
{
	namespace hp
	{
		// Define high-precision vector types using long double
		typedef vec<1, long double, highp> vec1hp;
		typedef vec<2, long double, highp> vec2hp;
		typedef vec<3, long double, highp> vec3hp;
		typedef vec<4, long double, highp> vec4hp;
		
		// Define high-precision vector types with default precision
		typedef vec<1, long double> vec1ld;
		typedef vec<2, long double> vec2ld;
		typedef vec<3, long double> vec3ld;
		typedef vec<4, long double> vec4ld;
		
		// Vector addition
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator+(vec<L, long double, Q> const& a, vec<L, long double, Q> const& b);
		
		// Vector subtraction
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator-(vec<L, long double, Q> const& a, vec<L, long double, Q> const& b);
		
		// Vector multiplication
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator*(vec<L, long double, Q> const& a, vec<L, long double, Q> const& b);
		
		// Vector division
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator/(vec<L, long double, Q> const& a, vec<L, long double, Q> const& b);
		
		// Scalar-vector multiplication
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator*(long double s, vec<L, long double, Q> const& v);
		
		// Vector-scalar multiplication
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator*(vec<L, long double, Q> const& v, long double s);
		
		// Vector-scalar division
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator/(vec<L, long double, Q> const& v, long double s);
		
		// Vector dot product
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER long double dot(vec<L, long double, Q> const& a, vec<L, long double, Q> const& b);
		
		// Vector cross product (only for 3D vectors)
		 template<qualifier Q>
		 GLM_FUNC_QUALIFIER vec<3, long double, Q> cross(vec<3, long double, Q> const& a, vec<3, long double, Q> const& b);
		
		// Vector length
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER long double length(vec<L, long double, Q> const& v);
		
		// Normalize vector
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> normalize(vec<L, long double, Q> const& v);
	}
}