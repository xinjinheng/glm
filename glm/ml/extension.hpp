/// @ref ml
/// @file glm/ml/extension.hpp

#pragma once

#include "matrix.hpp"
#include "activation.hpp"
#include "loss.hpp"

// Define the GLM_ML extension
#define GLM_ML_VERSION_MAJOR 1
#define GLM_ML_VERSION_MINOR 0
#define GLM_ML_VERSION_PATCH 0
#define GLM_ML_VERSION_REVISION 0

// Include all GLM core functionality
#include <glm/glm.hpp>

// Define namespace alias for convenience
namespace glm
{
	namespace ml = glm;
}