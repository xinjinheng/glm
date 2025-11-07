#define GLM_FORCE_DEBUG
#define GLM_FORCE_MESSAGES
#include <glm/glm.hpp>
#include <glm/simd/common.h>
#include <glm/ext/error_handling.hpp>
#include <iostream>
#include <cstdlib>
#include <cstddef>

int main()
{
	std::cout << "Testing SIMD pointer check mechanism..." << std::endl;

	// Test 1: Valid aligned pointer
	{
		alignas(16) float data[4] = {1.0f, 2.0f, 3.0f, 4.0f};
		try
		{
			glm::detail::simd::validate_pointer(data, 16);
			std::cout << "✓ Valid aligned pointer passed" << std::endl;
		}
		catch (const glm::iterators::null_pointer& e)
		{
			std::cout << "✗ Valid aligned pointer failed with null pointer exception: " << e.what() << std::endl;
			return 1;
		}
		catch (const glm::iterators::misaligned_pointer& e)
		{
			std::cout << "✗ Valid aligned pointer failed with misaligned exception: " << e.what() << std::endl;
			return 1;
		}
	}

	// Test 2: Null pointer
	{
		float* null_ptr = nullptr;
		try
		{
			glm::detail::simd::validate_pointer(null_ptr, 16);
			std::cout << "✗ Null pointer should have failed" << std::endl;
			return 1;
		}
		catch (const glm::iterators::null_pointer& e)
		{
			std::cout << "✓ Null pointer correctly caught: " << e.what() << std::endl;
		}
		catch (...) {
			std::cout << "✗ Null pointer caught wrong exception type" << std::endl;
			return 1;
		}
	}

	// Test 3: Misaligned pointer
	{
		char buffer[20];
		float* misaligned_ptr = reinterpret_cast<float*>(&buffer[1]); // 1 byte offset
		try
		{
			glm::detail::simd::validate_pointer(misaligned_ptr, 16);
			std::cout << "✗ Misaligned pointer should have failed" << std::endl;
			return 1;
		}
		catch (const glm::iterators::misaligned_pointer& e)
		{
			std::cout << "✓ Misaligned pointer correctly caught: " << e.what() << std::endl;
		}
		catch (...) {
			std::cout << "✗ Misaligned pointer caught wrong exception type" << std::endl;
			return 1;
		}
	}

	// Test 4: Safe pointer function
	{
		alignas(16) float data[4] = {1.0f, 2.0f, 3.0f, 4.0f};
		try
		{
			float* safe_ptr = glm::detail::simd::safe_ptr(data, 16);
			std::cout << "✓ Safe pointer function works for valid pointer" << std::endl;
		}
		catch (...) {
			std::cout << "✗ Safe pointer function failed for valid pointer" << std::endl;
			return 1;
		}
	}

	// Test 5: Matrix multiplication with valid pointers
	{
		alignas(16) glm::vec4 mat1[4] = {
			glm::vec4(1.0f, 0.0f, 0.0f, 0.0f),
			glm::vec4(0.0f, 1.0f, 0.0f, 0.0f),
			glm::vec4(0.0f, 0.0f, 1.0f, 0.0f),
			glm::vec4(0.0f, 0.0f, 0.0f, 1.0f)
		};
		alignas(16) glm::vec4 mat2[4] = {
			glm::vec4(2.0f, 0.0f, 0.0f, 0.0f),
			glm::vec4(0.0f, 2.0f, 0.0f, 0.0f),
			glm::vec4(0.0f, 0.0f, 2.0f, 0.0f),
			glm::vec4(0.0f, 0.0f, 0.0f, 2.0f)
		};
		alignas(16) glm::vec4 result[4];

		try
		{
			glm_mat4_add(mat1, mat2, result);
			std::cout << "✓ Matrix addition with valid pointers works" << std::endl;
		}
		catch (...) {
			std::cout << "✗ Matrix addition with valid pointers failed" << std::endl;
			return 1;
		}
	}

	std::cout << "\nAll tests passed!" << std::endl;
	return 0;
}
