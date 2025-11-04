/// @ref ml
/// @file glm/ml/activation.inl

#include "activation.hpp"

namespace glm
{
	namespace ml
	{
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<4, T, Q> sigmoid(vec<4, T, Q> const& x)
		{
			return static_cast<T>(1) / (static_cast<T>(1) + exp(-x));
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<4, 4, T, Q> sigmoid(mat<4, 4, T, Q> const& m)
		{
			mat<4, 4, T, Q> result;
			for (int i = 0; i < 4; ++i)
			{
				for (int j = 0; j < 4; ++j)
				{
					result[i][j] = static_cast<T>(1) / (static_cast<T>(1) + exp(-m[i][j]));
				}
			}
			return result;
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<4, T, Q> relu(vec<4, T, Q> const& x)
		{
			return max(x, static_cast<T>(0));
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<4, 4, T, Q> relu(mat<4, 4, T, Q> const& m)
		{
			mat<4, 4, T, Q> result;
			for (int i = 0; i < 4; ++i)
			{
				for (int j = 0; j < 4; ++j)
				{
					result[i][j] = max(m[i][j], static_cast<T>(0));
				}
			}
			return result;
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<4, T, Q> leakyRelu(vec<4, T, Q> const& x, T alpha)
		{
			return max(alpha * x, x);
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<4, 4, T, Q> leakyRelu(mat<4, 4, T, Q> const& m, T alpha)
		{
			mat<4, 4, T, Q> result;
			for (int i = 0; i < 4; ++i)
			{
				for (int j = 0; j < 4; ++j)
				{
					result[i][j] = max(alpha * m[i][j], m[i][j]);
				}
			}
			return result;
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<4, T, Q> tanh(vec<4, T, Q> const& x)
		{
			return glm::tanh(x);
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER mat<4, 4, T, Q> tanh(mat<4, 4, T, Q> const& m)
		{
			mat<4, 4, T, Q> result;
			for (int i = 0; i < 4; ++i)
			{
				for (int j = 0; j < 4; ++j)
				{
					result[i][j] = glm::tanh(m[i][j]);
				}
			}
			return result;
		}
		
		 template<typename T, qualifier Q>
		 GLM_FUNC_QUALIFIER vec<4, T, Q> softmax(vec<4, T, Q> const& x)
		{
			vec<4, T, Q> expValues = exp(x);
			T sumExp = expValues.x + expValues.y + expValues.z + expValues.w;
			return expValues / sumExp;
		}
	}
}