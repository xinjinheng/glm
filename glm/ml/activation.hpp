/// @ref ml
/// @file glm/ml/activation.hpp

#pragma once

#include <glm/glm.hpp>

namespace glm
{
	namespace ml
	{
		// Sigmoid activation function
		// f(x) = 1 / (1 + exp(-x))
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER vec<4, T, Q> sigmoid(vec<4, T, Q> const& x);
		
		// Sigmoid activation function for matrices
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER mat<4, 4, T, Q> sigmoid(mat<4, 4, T, Q> const& m);
		
		// ReLU activation function
		// f(x) = max(0, x)
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER vec<4, T, Q> relu(vec<4, T, Q> const& x);
		
		// ReLU activation function for matrices
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER mat<4, 4, T, Q> relu(mat<4, 4, T, Q> const& m);
		
		// Leaky ReLU activation function
		// f(x) = max(alpha * x, x)
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER vec<4, T, Q> leakyRelu(vec<4, T, Q> const& x, T alpha = T(0.01));
		
		// Leaky ReLU activation function for matrices
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER mat<4, 4, T, Q> leakyRelu(mat<4, 4, T, Q> const& m, T alpha = T(0.01));
		
		// Tanh activation function
		// f(x) = tanh(x)
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER vec<4, T, Q> tanh(vec<4, T, Q> const& x);
		
		// Tanh activation function for matrices
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER mat<4, 4, T, Q> tanh(mat<4, 4, T, Q> const& m);
		
		// Softmax activation function
		// f(x_i) = exp(x_i) / sum(exp(x_j)) for all j
		 template<typename T, qualifier Q = highp>
		 GLM_FUNC_QUALIFIER vec<4, T, Q> softmax(vec<4, T, Q> const& x);
	}
}