/// @ref hp
/// @file glm/hp/vector.inl

#include "vector.hpp"

namespace glm
{
	namespace hp
	{
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator+(vec<L, long double, Q> const& a, vec<L, long double, Q> const& b)
		{
			vec<L, long double, Q> result;
			for (length_t i = 0; i < L; ++i)
			{
				result[i] = a[i] + b[i];
			}
			return result;
		}
		
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator-(vec<L, long double, Q> const& a, vec<L, long double, Q> const& b)
		{
			vec<L, long double, Q> result;
			for (length_t i = 0; i < L; ++i)
			{
				result[i] = a[i] - b[i];
			}
			return result;
		}
		
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator*(vec<L, long double, Q> const& a, vec<L, long double, Q> const& b)
		{
			vec<L, long double, Q> result;
			for (length_t i = 0; i < L; ++i)
			{
				result[i] = a[i] * b[i];
			}
			return result;
		}
		
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator/(vec<L, long double, Q> const& a, vec<L, long double, Q> const& b)
		{
			vec<L, long double, Q> result;
			for (length_t i = 0; i < L; ++i)
			{
				result[i] = a[i] / b[i];
			}
			return result;
		}
		
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator*(long double s, vec<L, long double, Q> const& v)
		{
			vec<L, long double, Q> result;
			for (length_t i = 0; i < L; ++i)
			{
				result[i] = s * v[i];
			}
			return result;
		}
		
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator*(vec<L, long double, Q> const& v, long double s)
		{
			return s * v;
		}
		
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> operator/(vec<L, long double, Q> const& v, long double s)
		{
			return (static_cast<long double>(1) / s) * v;
		}
		
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER long double dot(vec<L, long double, Q> const& a, vec<L, long double, Q> const& b)
		{
			long double result = static_cast<long double>(0);
			for (length_t i = 0; i < L; ++i)
			{
				result += a[i] * b[i];
			}
			return result;
		}
		
		 template<qualifier Q>
		 GLM_FUNC_QUALIFIER vec<3, long double, Q> cross(vec<3, long double, Q> const& a, vec<3, long double, Q> const& b)
		{
			return vec<3, long double, Q>(
				a.y * b.z - a.z * b.y,
				a.z * b.x - a.x * b.z,
				a.x * b.y - a.y * b.x
			);
		}
		
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER long double length(vec<L, long double, Q> const& v)
		{
			return sqrt(dot(v, v));
		}
		
		 template<length_t L, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<L, long double, Q> normalize(vec<L, long double, Q> const& v)
		{
			long double len = length(v);
			return v / len;
		}
	}
}