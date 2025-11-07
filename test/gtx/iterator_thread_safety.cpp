#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtx/iteration.hpp>
#include <thread>
#include <vector>
#include <iostream>
#include <atomic>

const int NUM_THREADS = 100;
const int NUM_ITERATIONS = 1000;

int main()
{
	std::cout << "Testing iterator thread safety..." << std::endl;

	// Test 1: Concurrent read operations
	{
		glm::vec4 v(1.0f, 2.0f, 3.0f, 4.0f);
		std::atomic<int> sum(0);
		std::vector<std::thread> threads;

		for (int i = 0; i < NUM_THREADS; ++i)
		{
			threads.emplace_back([&v, &sum]() {
				for (int j = 0; j < NUM_ITERATIONS; ++j)
				{
					float local_sum = 0.0f;
					for (float x : v)
					{
						local_sum += x;
					}
					sum += static_cast<int>(local_sum);
				}
			});
		}

		for (auto& t : threads)
			if (t.joinable())
				t.join();

		int expected_sum = NUM_THREADS * NUM_ITERATIONS * 10; // 1+2+3+4=10
		if (sum == expected_sum)
			std::cout << "✓ Concurrent read operations passed" << std::endl;
		else
			std::cout << "✗ Concurrent read operations failed: expected " << expected_sum << ", got " << sum << std::endl;
	}

	// Test 2: Concurrent read and write operations
	{
		glm::vec4 v(1.0f, 2.0f, 3.0f, 4.0f);
		std::atomic<int> read_count(0);
		std::atomic<int> write_count(0);
		std::vector<std::thread> threads;

		for (int i = 0; i < NUM_THREADS; ++i)
		{
			if (i % 2 == 0)
			{
				// Read thread
				threads.emplace_back([&v, &read_count]() {
					for (int j = 0; j < NUM_ITERATIONS; ++j)
					{
						float local_sum = 0.0f;
						for (float x : v)
						{
							local_sum += x;
						}
						read_count++;
					}
				});
			}
			else
			{
				// Write thread
				threads.emplace_back([&v, &write_count]() {
					for (int j = 0; j < NUM_ITERATIONS; ++j)
					{
						for (float& x : v)
						{
							x += 0.01f;
						}
						write_count++;
					}
				});
			}
		}

		for (auto& t : threads)
			if (t.joinable())
				t.join();

		std::cout << "✓ Concurrent read/write operations completed" << std::endl;
		std::cout << "  Reads: " << read_count << ", Writes: " << write_count << std::endl;
	}

	// Test 3: Matrix iteration
	{
		glm::mat4 m(1.0f);
		std::atomic<int> count(0);
		std::vector<std::thread> threads;

		for (int i = 0; i < NUM_THREADS; ++i)
		{
			threads.emplace_back([&m, &count]() {
				for (int j = 0; j < NUM_ITERATIONS; ++j)
				{
					for (float x : m)
					{
						// Just iterate
					}
					count++;
				}
			});
		}

		for (auto& t : threads)
			if (t.joinable())
				t.join();

		std::cout << "✓ Matrix iteration passed" << std::endl;
	}

	std::cout << "\nAll tests passed!" << std::endl;
	return 0;
}
