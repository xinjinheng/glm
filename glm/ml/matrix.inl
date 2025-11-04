/// @ref ml
/// @file glm/ml/matrix.inl

#include "matrix.hpp"

namespace glm
{
	namespace ml
	{
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER void batchMat4Mul(
			const mat4x4<T, Q>* const A,
			const mat4x4<T, Q>* const B,
			mat4x4<T, Q>* const C,
			uint32_t batchSize
		)
		{
			for (uint32_t i = 0; i < batchSize; ++i)
			{
				C[i] = A[i] * B[i];
			}
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER void batchMat4Vec4Mul(
			const mat4x4<T, Q>* const A,
			const vec4<T, Q>* const v,
			vec4<T, Q>* const u,
			uint32_t batchSize
		)
		{
			for (uint32_t i = 0; i < batchSize; ++i)
			{
				u[i] = A[i] * v[i];
			}
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER void batchMat4Transpose(
			const mat4x4<T, Q>* const A,
			mat4x4<T, Q>* const B,
			uint32_t batchSize
		)
		{
			for (uint32_t i = 0; i < batchSize; ++i)
			{
				B[i] = transpose(A[i]);
			}
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER void batchMat4Add(
			const mat4x4<T, Q>* const A,
			const mat4x4<T, Q>* const B,
			mat4x4<T, Q>* const C,
			uint32_t batchSize
		)
		{
			for (uint32_t i = 0; i < batchSize; ++i)
			{
				C[i] = A[i] + B[i];
			}
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER void batchMat4Sub(
			const mat4x4<T, Q>* const A,
			const mat4x4<T, Q>* const B,
			mat4x4<T, Q>* const C,
			uint32_t batchSize
		)
		{
			for (uint32_t i = 0; i < batchSize; ++i)
			{
				C[i] = A[i] - B[i];
			}
		}
	}
}