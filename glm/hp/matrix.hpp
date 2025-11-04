/// @ref hp
/// @file glm/hp/matrix.hpp

#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/type_precision.hpp>
#include "vector.hpp"

namespace glm
{
	namespace hp
	{
		// Define high-precision matrix types using long double
		typedef mat<2, 2, long double, highp> mat2x2hp;
		typedef mat<2, 3, long double, highp> mat2x3hp;
		typedef mat<2, 4, long double, highp> mat2x4hp;
		typedef mat<3, 2, long double, highp> mat3x2hp;
		typedef mat<3, 3, long double, highp> mat3x3hp;
		typedef mat<3, 4, long double, highp> mat3x4hp;
		typedef mat<4, 2, long double, highp> mat4x2hp;
		typedef mat<4, 3, long double, highp> mat4x3hp;
		typedef mat<4, 4, long double, highp> mat4x4hp;
		
		// Define high-precision matrix types with default precision
		typedef mat<2, 2, long double> mat2x2ld;
		typedef mat<2, 3, long double> mat2x3ld;
		typedef mat<2, 4, long double> mat2x4ld;
		typedef mat<3, 2, long double> mat3x2ld;
		typedef mat<3, 3, long double> mat3x3ld;
		typedef mat<3, 4, long double> mat3x4ld;
		typedef mat<4, 2, long double> mat4x2ld;
		typedef mat<4, 3, long double> mat4x3ld;
		typedef mat<4, 4, long double> mat4x4ld;
		
		// Matrix addition
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, R, long double, Q> operator+(mat<C, R, long double, Q> const& a, mat<C, R, long double, Q> const& b);
		
		// Matrix subtraction
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, R, long double, Q> operator-(mat<C, R, long double, Q> const& a, mat<C, R, long double, Q> const& b);
		
		// Matrix multiplication
		 template<length_t C, length_t R, length_t S, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, S, long double, Q> operator*(mat<C, R, long double, Q> const& a, mat<R, S, long double, Q> const& b);
		
		// Matrix-vector multiplication
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<C, long double, Q> operator*(mat<C, R, long double, Q> const& m, vec<R, long double, Q> const& v);
		
		// Vector-matrix multiplication
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<R, long double, Q> operator*(vec<C, long double, Q> const& v, mat<C, R, long double, Q> const& m);
		
		// Scalar-matrix multiplication
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, R, long double, Q> operator*(long double s, mat<C, R, long double, Q> const& m);
		
		// Matrix-scalar multiplication
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, R, long double, Q> operator*(mat<C, R, long double, Q> const& m, long double s);
		
		// Matrix-scalar division
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, R, long double, Q> operator/(mat<C, R, long double, Q> const& m, long double s);
		
		// Matrix transpose
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<R, C, long double, Q> transpose(mat<C, R, long double, Q> const& m);
		
		// Matrix determinant
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER long double determinant(mat<C, R, long double, Q> const& m);
		
		// Matrix inverse
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, R, long double, Q> inverse(mat<C, R, long double, Q> const& m);
	}
}