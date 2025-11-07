/// @ref detail
/// @file glm/detail/matrix_alloc.hpp

#pragma once

#include <cstddef>
#include <new>
#include <vector>
#include <mutex>

namespace glm
{
namespace detail
{
	// Memory pool configuration
	#ifndef GLM_MEM_POOL_SIZE
	#	define GLM_MEM_POOL_SIZE 16
	#endif

	// Memory pool for matrix allocation
	class matrix_memory_pool
	{
	public:
		matrix_memory_pool()
		{
			// Initialize memory pool with preallocated blocks
			for (std::size_t i = 0; i < GLM_MEM_POOL_SIZE; ++i)
			{
				// Preallocate blocks of different sizes
				std::size_t size = (1 << (i + 2)) * sizeof(float); // 4, 8, 16, 32, ..., 16384 floats
				void* block = ::operator new(size);
				if (block)
					free_blocks.emplace_back(block, size);
			}
		}

		~matrix_memory_pool()
		{
			// Free all preallocated blocks
			for (auto& block : free_blocks)
				::operator delete(block.first);
			for (auto& block : used_blocks)
				::operator delete(block.first);
		}

		// Allocate memory from pool or heap
		void* allocate(std::size_t size)
		{
			std::lock_guard<std::mutex> lock(mutex);

			// Try to find a suitable block in the pool
			for (auto it = free_blocks.begin(); it != free_blocks.end(); ++it)
			{
				if (it->second >= size)
				{
					void* block = it->first;
					used_blocks.push_back(*it);
					free_blocks.erase(it);
					return block;
				}
			}

			// No suitable block in pool, use heap with nothrow
			void* block = ::operator new(size, std::nothrow);
			if (block)
				used_blocks.emplace_back(block, size);
			return block;
		}

		// Deallocate memory back to pool or heap
		void deallocate(void* ptr)
		{
			std::lock_guard<std::mutex> lock(mutex);

			for (auto it = used_blocks.begin(); it != used_blocks.end(); ++it)
			{
				if (it->first == ptr)
				{
					// Return block to pool if it's within pool size limits
					if (it->second <= (1 << 16) * sizeof(float)) // 65536 floats
						free_blocks.push_back(*it);
					else
						::operator delete(it->first);
					used_blocks.erase(it);
					return;
				}
			}
		}

	private:
		std::vector<std::pair<void*, std::size_t>> free_blocks;
		std::vector<std::pair<void*, std::size_t>> used_blocks;
		std::mutex mutex;
	};

	// Global memory pool instance
	inline matrix_memory_pool& get_memory_pool()
	{
		static matrix_memory_pool pool;
		return pool;
	}

	// Matrix allocation function with fallback
	template<typename T>
	GLM_FUNC_QUALIFIER T* matrix_alloc(std::size_t count)
	{
		std::size_t size = count * sizeof(T);
		void* ptr = get_memory_pool().allocate(size);
		if (!ptr)
		{
			// Try heap allocation with nothrow
			ptr = ::operator new(size, std::nothrow);
		}
		return static_cast<T*>(ptr);
	}

	// Matrix deallocation function
	template<typename T>
	GLM_FUNC_QUALIFIER void matrix_dealloc(T* ptr)
	{
		if (ptr)
		{
			get_memory_pool().deallocate(ptr);
		}
	}

	// Memory不足回调函数
	inline void memory_low_callback()
	{
		// Release temporary storage if available
		// This is a placeholder for future implementation
	}

	// Register memory low handler
	inline void register_memory_low_handler()
	{
		std::set_new_handler(memory_low_callback);
	}

} // namespace detail
} // namespace glm
