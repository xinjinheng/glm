/// @ref ml
/// @file glm/ml/loss.hpp

#pragma once

#include <glm/glm.hpp>

namespace glm
{
	namespace ml
	{
		// Mean Squared Error (MSE) loss
		// L = (1/n) * sum((y_true - y_pred)^2)
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER T meanSquaredError(vec<4, T, Q> const& y_true, vec<4, T, Q> const& y_pred);
		
		// Mean Squared Error (MSE) loss for batches
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER T meanSquaredErrorBatch(
			const vec<4, T, Q>* const y_true,
			const vec<4, T, Q>* const y_pred,
			uint32_t batchSize
		);
		
		// Cross-Entropy loss
		// L = -sum(y_true * log(y_pred))
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER T crossEntropy(vec<4, T, Q> const& y_true, vec<4, T, Q> const& y_pred);
		
		// Cross-Entropy loss for batches
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER T crossEntropyBatch(
			const vec<4, T, Q>* const y_true,
			const vec<4, T, Q>* const y_pred,
			uint32_t batchSize
		);
		
		// Binary Cross-Entropy loss
		// L = -(y_true * log(y_pred) + (1 - y_true) * log(1 - y_pred))
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER T binaryCrossEntropy(T const& y_true, T const& y_pred);
		
		// Binary Cross-Entropy loss for batches
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER T binaryCrossEntropyBatch(
			const vec<4, T, Q>* const y_true,
			const vec<4, T, Q>* const y_pred,
			uint32_t batchSize
		);
		
		// Huber loss
		// L = 0.5 * (y_true - y_pred)^2 if |y_true - y_pred| <= delta
		// L = delta * (|y_true - y_pred| - 0.5 * delta) otherwise
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER T huberLoss(vec<4, T, Q> const& y_true, vec<4, T, Q> const& y_pred, T delta = T(1.0));
		
		// Huber loss for batches
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER T huberLossBatch(
			const vec<4, T, Q>* const y_true,
			const vec<4, T, Q>* const y_pred,
			uint32_t batchSize,
			T delta = T(1.0)
		);
	}
}