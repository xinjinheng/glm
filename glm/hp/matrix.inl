/// @ref hp
/// @file glm/hp/matrix.inl

#include "matrix.hpp"
#include <cmath>

namespace glm
{
	namespace hp
	{
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, R, long double, Q> operator+(mat<C, R, long double, Q> const& a, mat<C, R, long double, Q> const& b)
		{
			mat<C, R, long double, Q> result;
			for (length_t i = 0; i < C; ++i)
			{
				for (length_t j = 0; j < R; ++j)
				{
					result[i][j] = a[i][j] + b[i][j];
				}
			}
			return result;
		}
		
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, R, long double, Q> operator-(mat<C, R, long double, Q> const& a, mat<C, R, long double, Q> const& b)
		{
			mat<C, R, long double, Q> result;
			for (length_t i = 0; i < C; ++i)
			{
				for (length_t j = 0; j < R; ++j)
				{
					result[i][j] = a[i][j] - b[i][j];
				}
			}
			return result;
		}
		
		 template<length_t C, length_t R, length_t S, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, S, long double, Q> operator*(mat<C, R, long double, Q> const& a, mat<R, S, long double, Q> const& b)
		{
			mat<C, S, long double, Q> result;
			for (length_t i = 0; i < C; ++i)
			{
				for (length_t j = 0; j < S; ++j)
				{
					long double sum = static_cast<long double>(0);
					for (length_t k = 0; k < R; ++k)
					{
						sum += a[i][k] * b[k][j];
					}
					result[i][j] = sum;
				}
			}
			return result;
		}
		
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<C, long double, Q> operator*(mat<C, R, long double, Q> const& m, vec<R, long double, Q> const& v)
		{
			vec<C, long double, Q> result;
			for (length_t i = 0; i < C; ++i)
			{
				long double sum = static_cast<long double>(0);
				for (length_t j = 0; j < R; ++j)
				{
					sum += m[i][j] * v[j];
				}
				result[i] = sum;
			}
			return result;
		}
		
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<R, long double, Q> operator*(vec<C, long double, Q> const& v, mat<C, R, long double, Q> const& m)
		{
			vec<R, long double, Q> result;
			for (length_t i = 0; i < R; ++i)
			{
				long double sum = static_cast<long double>(0);
				for (length_t j = 0; j < C; ++j)
				{
					sum += v[j] * m[j][i];
				}
				result[i] = sum;
			}
			return result;
		}
		
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, R, long double, Q> operator*(long double s, mat<C, R, long double, Q> const& m)
		{
			mat<C, R, long double, Q> result;
			for (length_t i = 0; i < C; ++i)
			{
				for (length_t j = 0; j < R; ++j)
				{
					result[i][j] = s * m[i][j];
				}
			}
			return result;
		}
		
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, R, long double, Q> operator*(mat<C, R, long double, Q> const& m, long double s)
		{
			return s * m;
		}
		
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<C, R, long double, Q> operator/(mat<C, R, long double, Q> const& m, long double s)
		{
			return (static_cast<long double>(1) / s) * m;
		}
		
		 template<length_t C, length_t R, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<R, C, long double, Q> transpose(mat<C, R, long double, Q> const& m)
		{
			mat<R, C, long double, Q> result;
			for (length_t i = 0; i < C; ++i)
			{
				for (length_t j = 0; j < R; ++j)
				{
					result[j][i] = m[i][j];
				}
			}
			return result;
		}
		
		// 2x2 matrix determinant
		 template<qualifier Q>
		 GLM_FUNC_QUALIFIER long double determinant(mat<2, 2, long double, Q> const& m)
		{
			return m[0][0] * m[1][1] - m[0][1] * m[1][0];
		}
		
		// 3x3 matrix determinant
		 template<qualifier Q>
		 GLM_FUNC_QUALIFIER long double determinant(mat<3, 3, long double, Q> const& m)
		{
			return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) - 
				   m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) + 
				   m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
		}
		
		// 4x4 matrix determinant
		 template<qualifier Q>
		 GLM_FUNC_QUALIFIER long double determinant(mat<4, 4, long double, Q> const& m)
		{
			long double det = static_cast<long double>(0);
			mat<3, 3, long double, Q> sub;
			
			for (length_t i = 0; i < 4; ++i)
			{
				// Create submatrix
				length_t subi = 0;
				for (length_t j = 1; j < 4; ++j)
				{
					length_t subj = 0;
					for (length_t k = 0; k < 4; ++k)
					{
						if (k == i)
							continue;
						sub[subi][subj] = m[j][k];
						subj++;
					}
					subi++;
				}
				
				// Calculate cofactor
				long double cofactor = determinant(sub);
				if (i % 2 == 1)
					cofactor = -cofactor;
				
				det += m[0][i] * cofactor;
			}
			
			return det;
		}
		
		// 2x2 matrix inverse
		 template<qualifier Q>
		 GLM_FUNC_QUALIFIER mat<2, 2, long double, Q> inverse(mat<2, 2, long double, Q> const& m)
		{
			long double det = determinant(m);
			if (det == static_cast<long double>(0))
				return mat<2, 2, long double, Q>(1);
			
			long double invDet = static_cast<long double>(1) / det;
			
			return mat<2, 2, long double, Q>(
				m[1][1] * invDet, -m[0][1] * invDet,
				-m[1][0] * invDet, m[0][0] * invDet
			);
		}
		
		// 3x3 matrix inverse
		 template<qualifier Q>
		 GLM_FUNC_QUALIFIER mat<3, 3, long double, Q> inverse(mat<3, 3, long double, Q> const& m)
		{
			long double det = determinant(m);
			if (det == static_cast<long double>(0))
				return mat<3, 3, long double, Q>(1);
			
			long double invDet = static_cast<long double>(1) / det;
			mat<3, 3, long double, Q> adjugate;
			
			// Calculate adjugate matrix
			adjugate[0][0] = determinant(mat<2, 2, long double, Q>(m[1][1], m[1][2], m[2][1], m[2][2]));
			adjugate[0][1] = -determinant(mat<2, 2, long double, Q>(m[1][0], m[1][2], m[2][0], m[2][2]));
			adjugate[0][2] = determinant(mat<2, 2, long double, Q>(m[1][0], m[1][1], m[2][0], m[2][1]));
			
			adjugate[1][0] = -determinant(mat<2, 2, long double, Q>(m[0][1], m[0][2], m[2][1], m[2][2]));
			adjugate[1][1] = determinant(mat<2, 2, long double, Q>(m[0][0], m[0][2], m[2][0], m[2][2]));
			adjugate[1][2] = -determinant(mat<2, 2, long double, Q>(m[0][0], m[0][1], m[2][0], m[2][1]));
			
			adjugate[2][0] = determinant(mat<2, 2, long double, Q>(m[0][1], m[0][2], m[1][1], m[1][2]));
			adjugate[2][1] = -determinant(mat<2, 2, long double, Q>(m[0][0], m[0][2], m[1][0], m[1][2]));
			adjugate[2][2] = determinant(mat<2, 2, long double, Q>(m[0][0], m[0][1], m[1][0], m[1][1]));
			
			return transpose(adjugate) * invDet;
		}
	}
}