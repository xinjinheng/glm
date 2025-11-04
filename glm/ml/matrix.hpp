/// @ref ml
/// @file glm/ml/matrix.hpp

#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace glm
{
	namespace ml
	{
		// Batch matrix multiplication
		// Performs multiplication of multiple matrices in a batch
		// Input: batch of matrices A (size: batchSize x rowsA x colsA)
		// Input: batch of matrices B (size: batchSize x colsA x colsB)
		// Output: batch of matrices C (size: batchSize x rowsA x colsB)
		// where C[i] = A[i] * B[i] for each i in 0..batchSize-1
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER void batchMat4Mul(
			const mat4x4<T, Q>* const A,
			const mat4x4<T, Q>* const B,
			mat4x4<T, Q>* const C,
			uint32_t batchSize
		);
		
		// Batch matrix-vector multiplication
		// Performs multiplication of multiple matrices with multiple vectors in a batch
		// Input: batch of matrices A (size: batchSize x rowsA x colsA)
		// Input: batch of vectors v (size: batchSize x colsA)
		// Output: batch of vectors u (size: batchSize x rowsA)
		// where u[i] = A[i] * v[i] for each i in 0..batchSize-1
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER void batchMat4Vec4Mul(
			const mat4x4<T, Q>* const A,
			const vec4<T, Q>* const v,
			vec4<T, Q>* const u,
			uint32_t batchSize
		);
		
		// Transpose a batch of matrices
		// Input: batch of matrices A (size: batchSize x rows x cols)
		// Output: batch of matrices B (size: batchSize x cols x rows)
		// where B[i] = transpose(A[i]) for each i in 0..batchSize-1
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER void batchMat4Transpose(
			const mat4x4<T, Q>* const A,
			mat4x4<T, Q>* const B,
			uint32_t batchSize
		);
		
		// Batch matrix addition
		// Performs addition of multiple matrices in a batch
		// Input: batch of matrices A (size: batchSize x rows x cols)
		// Input: batch of matrices B (size: batchSize x rows x cols)
		// Output: batch of matrices C (size: batchSize x rows x cols)
		// where C[i] = A[i] + B[i] for each i in 0..batchSize-1
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER void batchMat4Add(
			const mat4x4<T, Q>* const A,
			const mat4x4<T, Q>* const B,
			mat4x4<T, Q>* const C,
			uint32_t batchSize
		);
		
		// Batch matrix subtraction
		// Performs subtraction of multiple matrices in a batch
		// Input: batch of matrices A (size: batchSize x rows x cols)
		// Input: batch of matrices B (size: batchSize x rows x cols)
		// Output: batch of matrices C (size: batchSize x rows x cols)
		// where C[i] = A[i] - B[i] for each i in 0..batchSize-1
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER void batchMat4Sub(
			const mat4x4<T, Q>* const A,
			const mat4x4<T, Q>* const B,
			mat4x4<T, Q>* const C,
			uint32_t batchSize
		);
	}
}