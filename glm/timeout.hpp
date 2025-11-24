#pragma once

#include "exception.hpp"
#include <chrono>
#include <functional>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>

namespace glm
{
    /// @defgroup timeout Timeout handling
    /// @brief Timeout handling functionality for network and IO operations
    /// @ingroup core

    /// @addtogroup timeout
    /// @{

    /// Timeout configuration
    struct timeout_config
    {
        std::chrono::milliseconds timeout_duration;  ///< Timeout duration in milliseconds
        int max_retries;                              ///< Maximum number of retries
        std::chrono::milliseconds retry_delay;        ///< Delay between retries in milliseconds
        bool enable_timeout;                          ///< Enable timeout functionality
        bool enable_retries;                          ///< Enable retry functionality

        timeout_config()
            : timeout_duration(5000) // 5 seconds
            , max_retries(3)
            , retry_delay(1000) // 1 second
            , enable_timeout(true)
            , enable_retries(true)
        {}
    };

    /// Timeout result
    enum class timeout_result
    {
        success,        ///< Operation succeeded
        timeout,        ///< Operation timed out
        failed,         ///< Operation failed without timeout
        retry_limit     ///< Maximum retry limit reached
    };

    /// Timeout utility class
    class GLM_FUNC_DECL timeout_util
    {
    public:
        /// Execute a function with timeout and retry logic
        template<typename Func, typename... Args>
        static timeout_result execute_with_timeout(const timeout_config& config,
                                                  Func&& func,
                                                  Args&&... args)
        {
            if (!config.enable_timeout && !config.enable_retries)
            {
                try
                {
                    std::forward<Func>(func)(std::forward<Args>(args)...);
                    return timeout_result::success;
                }
                catch (const std::exception&)
                {
                    return timeout_result::failed;
                }
            }

            int retry_count = 0;
            
            while (true)
            {
                std::atomic<bool> completed(false);
                std::atomic<bool> timed_out(false);
                std::exception_ptr exception_ptr;
                
                std::thread worker_thread([&]()
                {
                    try
                    {
                        std::forward<Func>(func)(std::forward<Args>(args)...);
                        completed.store(true);
                    }
                    catch (...)
                    {
                        exception_ptr = std::current_exception();
                        completed.store(true);
                    }
                });

                if (config.enable_timeout)
                {
                    // Wait for either completion or timeout
                    std::thread timeout_thread([&]()
                    {
                        std::this_thread::sleep_for(config.timeout_duration);
                        if (!completed.load())
                        {
                            timed_out.store(true);
                        }
                    });

                    // Wait for completion
                    while (!completed.load() && !timed_out.load())
                    {
                        std::this_thread::sleep_for(std::chrono::milliseconds(10));
                    }

                    if (timed_out.load())
                    {
                        // Timeout occurred
                        timeout_thread.join();
                        
                        // Try to detach the worker thread (we can't join it as it's still running)
                        if (worker_thread.joinable())
                        {
                            worker_thread.detach();
                        }
                        
                        if (config.enable_retries && retry_count < config.max_retries)
                        {
                            retry_count++;
                            std::this_thread::sleep_for(config.retry_delay);
                            continue;
                        }
                        else
                        {
                            return config.enable_retries ? timeout_result::retry_limit : timeout_result::timeout;
                        }
                    }
                    else
                    {
                        // Operation completed
                        timeout_thread.join();
                    }
                }
                else
                {
                    // No timeout, just wait for completion
                    worker_thread.join();
                }

                // Check if an exception was thrown
                if (exception_ptr)
                {
                    if (config.enable_retries && retry_count < config.max_retries)
                    {
                        retry_count++;
                        std::this_thread::sleep_for(config.retry_delay);
                        continue;
                    }
                    else
                    {
                        // Re-throw the exception if we've exhausted retries
                        std::rethrow_exception(exception_ptr);
                    }
                }
                
                return timeout_result::success;
            }
        }

        /// Execute a function with timeout and return the result
        template<typename Func, typename... Args>
        static std::pair<timeout_result, decltype(std::declval<Func>()(std::declval<Args>()...))>
        execute_with_timeout_result(const timeout_config& config,
                                   Func&& func,
                                   Args&&... args)
        {
            using result_type = decltype(std::declval<Func>()(std::declval<Args>()...));
            result_type result;
            
            timeout_result status = execute_with_timeout(config,
                [&](Args&&... inner_args)
                {
                    result = std::forward<Func>(func)(std::forward<Args>(inner_args)...);
                },
                std::forward<Args>(args)...);
            
            return {status, result};
        }

        /// Check if a timeout has occurred
        static bool is_timeout(const std::chrono::steady_clock::time_point& start_time,
                              const std::chrono::milliseconds& timeout_duration)
        {
            return std::chrono::steady_clock::now() - start_time >= timeout_duration;
        }

        /// Wait for a condition with timeout
        template<typename Predicate>
        static bool wait_for_condition(std::condition_variable& cv,
                                      std::unique_lock<std::mutex>& lock,
                                      const std::chrono::milliseconds& timeout_duration,
                                      Predicate predicate)
        {
            return cv.wait_for(lock, timeout_duration, predicate);
        }
    };

    /// @} 

    /// @defgroup timeout_macros Timeout macros
    /// @brief Macros for timeout handling
    /// @ingroup timeout

    /// @addtogroup timeout_macros
    /// @{

    /// Execute a function with default timeout configuration
    #define GLM_EXECUTE_WITH_TIMEOUT(func, ...) \
        glm::timeout_util::execute_with_timeout(glm::timeout_config(), func, ##__VA_ARGS__)

    /// Execute a function with custom timeout configuration
    #define GLM_EXECUTE_WITH_TIMEOUT_CONFIG(config, func, ...) \
        glm::timeout_util::execute_with_timeout(config, func, ##__VA_ARGS__)

    /// Execute a function with timeout and return the result
    #define GLM_EXECUTE_WITH_TIMEOUT_RESULT(func, ...) \
        glm::timeout_util::execute_with_timeout_result(glm::timeout_config(), func, ##__VA_ARGS__)

    /// @}
} // namespace glm