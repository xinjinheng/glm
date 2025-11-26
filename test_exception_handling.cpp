#define GLM_FORCE_SWIZZLE
#include <glm/gtc/exception.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <iostream>

int main()
{
    std::cout << "Testing GLM exception handling..." << std::endl;
    
    // Test 1: Normalize zero vector
    std::cout << "\nTest 1: Normalize zero vector" << std::endl;
    try
    {
        glm::vec3 zero_vector(0.0f, 0.0f, 0.0f);
        glm::vec3 normalized = glm::normalize(zero_vector);
        std::cout << "ERROR: No exception thrown!" << std::endl;
    }
    catch(const glm::exception& e)
    {
        std::cout << "SUCCESS: Exception thrown!" << std::endl;
        std::cout << "  Type: " << static_cast<int>(e.type()) << std::endl;
        std::cout << "  Severity: " << static_cast<int>(e.severity()) << std::endl;
        std::cout << "  Message: " << e.what() << std::endl;
        std::cout << "  Function: " << e.context().function_name << std::endl;
        std::cout << "  File: " << e.context().file_name << std::endl;
        std::cout << "  Line: " << e.context().line_number << std::endl;
    }
    catch(...)
    {
        std::cout << "ERROR: Unknown exception thrown!" << std::endl;
    }
    
    // Test 2: Inverse transpose of matrix with zero determinant
    std::cout << "\nTest 2: Inverse transpose of matrix with zero determinant" << std::endl;
    try
    {
        // Create a matrix with zero determinant
        glm::mat3 zero_det_matrix(0.0f, 1.0f, 2.0f,
                                 3.0f, 4.0f, 5.0f,
                                 6.0f, 7.0f, 8.0f);
        glm::mat3 inverse = glm::inverseTranspose(zero_det_matrix);
        std::cout << "ERROR: No exception thrown!" << std::endl;
    }
    catch(const glm::exception& e)
    {
        std::cout << "SUCCESS: Exception thrown!" << std::endl;
        std::cout << "  Type: " << static_cast<int>(e.type()) << std::endl;
        std::cout << "  Severity: " << static_cast<int>(e.severity()) << std::endl;
        std::cout << "  Message: " << e.what() << std::endl;
        std::cout << "  Function: " << e.context().function_name << std::endl;
        std::cout << "  File: " << e.context().file_name << std::endl;
        std::cout << "  Line: " << e.context().line_number << std::endl;
    }
    catch(...)
    {
        std::cout << "ERROR: Unknown exception thrown!" << std::endl;
    }
    
    // Test 3: Normalize non-zero vector (should not throw)
    std::cout << "\nTest 3: Normalize non-zero vector" << std::endl;
    try
    {
        glm::vec3 non_zero_vector(1.0f, 2.0f, 3.0f);
        glm::vec3 normalized = glm::normalize(non_zero_vector);
        std::cout << "SUCCESS: No exception thrown!" << std::endl;
        std::cout << "  Normalized vector: (" << normalized.x << ", " << normalized.y << ", " << normalized.z << ")" << std::endl;
    }
    catch(const glm::exception& e)
    {
        std::cout << "ERROR: Unexpected exception thrown!" << std::endl;
        std::cout << "  Message: " << e.what() << std::endl;
    }
    catch(...)
    {
        std::cout << "ERROR: Unknown exception thrown!" << std::endl;
    }
    
    // Test 4: Inverse transpose of matrix with non-zero determinant (should not throw)
    std::cout << "\nTest 4: Inverse transpose of matrix with non-zero determinant" << std::endl;
    try
    {
        // Create a matrix with non-zero determinant
        glm::mat3 non_zero_det_matrix(1.0f, 0.0f, 0.0f,
                                     0.0f, 2.0f, 0.0f,
                                     0.0f, 0.0f, 3.0f);
        glm::mat3 inverse = glm::inverseTranspose(non_zero_det_matrix);
        std::cout << "SUCCESS: No exception thrown!" << std::endl;
        std::cout << "  Inverse matrix: " << std::endl;
        std::cout << "    (" << inverse[0][0] << ", " << inverse[0][1] << ", " << inverse[0][2] << ")" << std::endl;
        std::cout << "    (" << inverse[1][0] << ", " << inverse[1][1] << ", " << inverse[1][2] << ")" << std::endl;
        std::cout << "    (" << inverse[2][0] << ", " << inverse[2][1] << ", " << inverse[2][2] << ")" << std::endl;
    }
    catch(const glm::exception& e)
    {
        std::cout << "ERROR: Unexpected exception thrown!" << std::endl;
        std::cout << "  Message: " << e.what() << std::endl;
    }
    catch(...)
    {
        std::cout << "ERROR: Unknown exception thrown!" << std::endl;
    }
    
    std::cout << "\nTest completed!" << std::endl;
    return 0;
}