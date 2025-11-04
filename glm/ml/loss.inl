/// @ref ml
/// @file glm/ml/loss.inl

#include "loss.hpp"

namespace glm
{
	namespace ml
	{
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER T meanSquaredError(vec<4, T, Q> const& y_true, vec<4, T, Q> const& y_pred)
		{
			vec<4, T, Q> diff = y_true - y_pred;
			vec<4, T, Q> squaredDiff = diff * diff;
			return (squaredDiff.x + squaredDiff.y + squaredDiff.z + squaredDiff.w) / static_cast<T>(4);
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER T meanSquaredErrorBatch(
			const vec<4, T, Q>* const y_true,
			const vec<4, T, Q>* const y_pred,
			uint32_t batchSize
		)
		{
			T totalLoss = static_cast<T>(0);
			for (uint32_t i = 0; i < batchSize; ++i)
			{
				totalLoss += meanSquaredError(y_true[i], y_pred[i]);
			}
			return totalLoss / static_cast<T>(batchSize);
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER T crossEntropy(vec<4, T, Q> const& y_true, vec<4, T, Q> const& y_pred)
		{
			// Add a small epsilon to avoid log(0)
			T epsilon = static_cast<T>(1e-7);
			vec<4, T, Q> clippedPred = clamp(y_pred, epsilon, static_cast<T>(1) - epsilon);
			vec<4, T, Q> logPred = log(clippedPred);
			vec<4, T, Q> loss = -y_true * logPred;
			return loss.x + loss.y + loss.z + loss.w;
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER T crossEntropyBatch(
			const vec<4, T, Q>* const y_true,
			const vec<4, T, Q>* const y_pred,
			uint32_t batchSize
		)
		{
			T totalLoss = static_cast<T>(0);
			for (uint32_t i = 0; i < batchSize; ++i)
			{
				totalLoss += crossEntropy(y_true[i], y_pred[i]);
			}
			return totalLoss / static_cast<T>(batchSize);
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER T binaryCrossEntropy(T const& y_true, T const& y_pred)
		{
			// Add a small epsilon to avoid log(0)
			T epsilon = static_cast<T>(1e-7);
			T clippedPred = clamp(y_pred, epsilon, static_cast<T>(1) - epsilon);
			return -(y_true * log(clippedPred) + (static_cast<T>(1) - y_true) * log(static_cast<T>(1) - clippedPred));
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER T binaryCrossEntropyBatch(
			const vec<4, T, Q>* const y_true,
			const vec<4, T, Q>* const y_pred,
			uint32_t batchSize
		)
		{
			T totalLoss = static_cast<T>(0);
			for (uint32_t i = 0; i < batchSize; ++i)
			{
				for (int j = 0; j < 4; ++j)
				{
					totalLoss += binaryCrossEntropy(y_true[i][j], y_pred[i][j]);
				}
			}
			return totalLoss / (static_cast<T>(batchSize) * static_cast<T>(4));
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER T huberLoss(vec<4, T, Q> const& y_true, vec<4, T, Q> const& y_pred, T delta)
		{
			vec<4, T, Q> diff = y_true - y_pred;
			vec<4, T, Q> absDiff = abs(diff);
			vec<4, T, Q> squaredLoss = static_cast<T>(0.5) * diff * diff;
			vec<4, T, Q> linearLoss = delta * (absDiff - static_cast<T>(0.5) * delta);
			
			vec<4, T, Q> loss;
			for (int i = 0; i < 4; ++i)
			{
				loss[i] = (absDiff[i] <= delta) ? squaredLoss[i] : linearLoss[i];
			}
			
			return loss.x + loss.y + loss.z + loss.w;
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER T huberLossBatch(
			const vec<4, T, Q>* const y_true,
			const vec<4, T, Q>* const y_pred,
			uint32_t batchSize,
			T delta
		)
		{
			T totalLoss = static_cast<T>(0);
			for (uint32_t i = 0; i < batchSize; ++i)
			{
				totalLoss += huberLoss(y_true[i], y_pred[i], delta);
			}
			return totalLoss / static_cast<T>(batchSize);
		}
	}
}