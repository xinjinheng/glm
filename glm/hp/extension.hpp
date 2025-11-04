/// @ref hp
/// @file glm/hp/extension.hpp

#pragma once

#include "vector.hpp"
#include "matrix.hpp"
#include "geometric.hpp"
#include "trigonometric.hpp"

// Define the GLM_HP extension
#define GLM_HP_VERSION_MAJOR 1
#define GLM_HP_VERSION_MINOR 0
#define GLM_HP_VERSION_PATCH 0
#define GLM_HP_VERSION_REVISION 0

// Include all GLM core functionality
#include <glm/glm.hpp>

// Define namespace alias for convenience
namespace glm
{
	namespace hp = glm;
}