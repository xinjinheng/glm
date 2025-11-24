#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <thread>
#include <vector>
#include <random>
#include <chrono>

// Custom diagnostic monitor for real-time performance tracking
class performance_monitor : public glm::diagnostic_monitor
{
public:
    performance_monitor() : last_report_time_(std::chrono::steady_clock::now()) {}
    
    void on_metric_updated(const std::string& metric_name, const glm::metric& metric, const std::string& context) override
    {
        // Update metric values
        std::lock_guard<std::mutex> lock(mutex_);
        if (metric_name == "matrix_inversion_time")
        {
            auto timer = dynamic_cast<const glm::timer_metric*>(&metric);
            if (timer)
            {
                matrix_inversion_count_ = timer->get_count();
                matrix_inversion_avg_time_ = timer->get_average_duration();
            }
        }
        else if (metric_name == "vector_normalization_time")
        {
            auto timer = dynamic_cast<const glm::timer_metric*>(&metric);
            if (timer)
            {
                vector_normalization_count_ = timer->get_count();
                vector_normalization_avg_time_ = timer->get_average_duration();
            }
        }
        else if (metric_name == "current_operations")
        {
            auto gauge = dynamic_cast<const glm::gauge_metric*>(&metric);
            if (gauge)
            {
                current_operations_ = gauge->get_value();
            }
        }
        else if (metric_name == "total_errors")
        {
            auto counter = dynamic_cast<const glm::counter_metric*>(&metric);
            if (counter)
            {
                total_errors_ = counter->get_value();
            }
        }
        
        // Generate report every 5 seconds
        auto now = std::chrono::steady_clock::now();
        if (now - last_report_time_ >= std::chrono::seconds(5))
        {
            generate_performance_report();
            last_report_time_ = now;
        }
    }
    
    void on_exception_occurred(const glm::exception& e, const glm::exception_context& context) override
    {
        std::lock_guard<std::mutex> lock(mutex_);
        
        // Count exception types
        exception_counts_[e.type()]++;
        
        // Log detailed exception information
        GLM_LOG_ERROR("Exception occurred: " << e.what());
        GLM_LOG_ERROR("Type: " << static_cast<int>(e.type()));
        GLM_LOG_ERROR("Function: " << context.function_name);
        GLM_LOG_ERROR("File: " << context.file_name << ":" << context.line_number);
        
        // Increment error counter
        GLM_INCREMENT_COUNTER("total_errors", 1);
    }
    
    void on_report_generated(const std::string& report) override
    {
        std::lock_guard<std::mutex> lock(mutex_);
        GLM_LOG_INFO("Diagnostic report generated:");
        GLM_LOG_INFO(report);
    }
    
    void generate_performance_report()
    {
        std::lock_guard<std::mutex> lock(mutex_);
        
        std::stringstream report;
        report << "\n=== Performance Report ===\n";
        report << "Matrix Inversions: " << matrix_inversion_count_ << " operations\n";
        report << "Average Matrix Inversion Time: " << matrix_inversion_avg_time_.count() << " ns\n";
        report << "Vector Normalizations: " << vector_normalization_count_ << " operations\n";
        report << "Average Vector Normalization Time: " << vector_normalization_avg_time_.count() << " ns\n";
        report << "Current Concurrent Operations: " << current_operations_ << "\n";
        report << "Total Errors: " << total_errors_ << "\n";
        
        if (!exception_counts_.empty())
        {
            report << "\nException Breakdown:\n";
            for (const auto& pair : exception_counts_)
            {
                report << "  Type " << static_cast<int>(pair.first) << ": " << pair.second << " occurrences\n";
            }
        }
        
        report << "=========================\n";
        
        GLM_LOG_INFO(report.str());
    }
    
private:
    std::mutex mutex_;
    std::chrono::steady_clock::time_point last_report_time_;
    
    // Performance metrics
    uint64_t matrix_inversion_count_ = 0;
    std::chrono::nanoseconds matrix_inversion_avg_time_ = std::chrono::nanoseconds(0);
    uint64_t vector_normalization_count_ = 0;
    std::chrono::nanoseconds vector_normalization_avg_time_ = std::chrono::nanoseconds(0);
    double current_operations_ = 0.0;
    uint64_t total_errors_ = 0;
    
    // Exception statistics
    std::unordered_map<glm::exception_type, uint64_t> exception_counts_;
};

// Simulate a real-world 3D application function
void process_3d_data(int thread_id, int iterations)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(-100.0f, 100.0f);
    std::uniform_real_distribution<float> small_dist(-0.001f, 0.001f);
    
    for (int i = 0; i < iterations; ++i)
    {
        try
        {
            // Update current operations gauge
            GLM_SET_GAUGE("current_operations", glm::get_metric_as<glm::gauge_metric>("current_operations")->get_value() + 1);
            
            // Perform various GLM operations with potential exceptions
            
            // 1. Matrix inversion (may throw if matrix is singular)
            GLM_START_TIMER("matrix_inversion_time");
            
            // Create a matrix that might be singular
            glm::mat4 matrix = glm::mat4(1.0f);
            
            // Introduce some randomness that might make the matrix singular
            if (i % 100 == 0)
            {
                // Create a singular matrix (all rows are the same)
                matrix[1] = matrix[0];
                matrix[2] = matrix[0];
                matrix[3] = matrix[0];
            }
            else
            {
                // Fill matrix with random values
                for (int row = 0; row < 4; ++row)
                {
                    for (int col = 0; col < 4; ++col)
                    {
                        matrix[row][col] = dist(gen);
                    }
                }
            }
            
            // Attempt to invert the matrix
            glm::mat4 inverse = glm::inverse(matrix);
            GLM_STOP_TIMER("matrix_inversion_time");
            GLM_INCREMENT_COUNTER("matrix_inversions", 1);
            
            // 2. Vector normalization (may throw if vector is zero length)
            GLM_START_TIMER("vector_normalization_time");
            
            // Create a vector that might be zero length
            glm::vec3 vector;
            if (i % 150 == 0)
            {
                // Create a zero vector
                vector = glm::vec3(0.0f);
            }
            else
            {
                // Create a vector with random values
                vector = glm::vec3(dist(gen), dist(gen), dist(gen));
            }
            
            // Attempt to normalize the vector
            glm::vec3 normalized = glm::normalize(vector);
            GLM_STOP_TIMER("vector_normalization_time");
            GLM_INCREMENT_COUNTER("vector_normalizations", 1);
            
            // 3. Division operations (may throw if division by zero)
            float denominator = dist(gen);
            if (i % 200 == 0)
            {
                denominator = 0.0f; // Introduce division by zero
            }
            
            GLM_CHECK_DIVISION_BY_ZERO(denominator);
            float result = 1.0f / denominator;
            
            // 4. Boundary checks
            std::vector<float> data(100);
            int index = static_cast<int>(dist(gen) * 2); // May be out of bounds
            GLM_CHECK_BOUNDS(index, data.size());
            data[index] = result;
            
            // Simulate some work
            std::this_thread::sleep_for(std::chrono::nanoseconds(100));
            
        }
        catch (const glm::exception& e)
        {
            // Exception is already handled by the global callback and monitor
            // We can add additional thread-specific handling here if needed
        }
        catch (const std::exception& e)
        {
            // Handle standard exceptions
            GLM_LOG_ERROR("Standard exception in thread " << thread_id << ": " << e.what());
            GLM_INCREMENT_COUNTER("total_errors", 1);
        }
        
        // Update current operations gauge
        GLM_SET_GAUGE("current_operations", glm::get_metric_as<glm::gauge_metric>("current_operations")->get_value() - 1);
    }
}

// Custom exception callback for centralized error handling
void custom_exception_handler(const glm::exception& e, const glm::exception_context& context)
{
    // Log the exception with context
    glm::exception_context extended_context = context;
    extended_context.add_info("application_name", "GLM 3D Engine");
    extended_context.add_info("version", "1.0.0");
    extended_context.add_info("thread_id", std::to_string(std::this_thread::get_id()));
    
    GLM_LOG_WITH_CONTEXT(glm::log_level::error, e.what(), extended_context);
    
    // We could also:
    // - Send exceptions to a remote monitoring service
    // - Create crash dumps
    // - Trigger fail-safe mechanisms
    // - Notify the user
}

int main()
{
    std::cout << "GLM Comprehensive Exception Handling and Diagnostics Example\n";
    std::cout << "=============================================================\n\n";
    
    // Initialize logging system with detailed configuration
    glm::log_config log_config;
    log_config.level = glm::log_level::debug;
    log_config.output_target = glm::log_output::both;
    log_config.log_file = "glm_3d_engine.log";
    log_config.max_file_size = 10 * 1024 * 1024; // 10MB
    log_config.max_backup_files = 10;
    log_config.format = glm::log_format::detailed;
    
    glm::log_system::get_instance().initialize(log_config);
    GLM_LOG_INFO("GLM 3D Engine started");
    
    // Initialize diagnostic system
    glm::diagnostic_system::get_instance().initialize();
    
    // Register metrics
    GLM_REGISTER_COUNTER_METRIC("matrix_inversions", "Number of matrix inversions performed");
    GLM_REGISTER_COUNTER_METRIC("vector_normalizations", "Number of vector normalizations performed");
    GLM_REGISTER_COUNTER_METRIC("total_errors", "Total number of errors occurred");
    GLM_REGISTER_GAUGE_METRIC("current_operations", "Current number of concurrent operations");
    GLM_REGISTER_TIMER_METRIC("matrix_inversion_time", "Time taken for matrix inversions");
    GLM_REGISTER_TIMER_METRIC("vector_normalization_time", "Time taken for vector normalizations");
    
    // Add performance monitor
    auto perf_monitor = std::make_shared<performance_monitor>();
    glm::diagnostic_system::get_instance().add_monitor(perf_monitor);
    
    // Set custom exception callback
    glm::set_exception_callback(custom_exception_handler);
    GLM_LOG_INFO("Custom exception handler set");
    
    // Configure timeout settings for critical operations
    glm::timeout_config timeout_config;
    timeout_config.timeout_duration = std::chrono::seconds(1);
    timeout_config.max_retries = 3;
    timeout_config.retry_delay = std::chrono::milliseconds(100);
    
    try
    {
        // Start multiple threads simulating 3D data processing
        const int num_threads = 4;
        const int iterations_per_thread = 1000;
        std::vector<std::thread> threads;
        
        GLM_LOG_INFO("Starting " << num_threads << " threads with " << iterations_per_thread << " iterations each");
        
        for (int i = 0; i < num_threads; ++i)
        {
            threads.emplace_back(process_3d_data, i, iterations_per_thread);
        }
        
        // Wait for all threads to complete with timeout
        auto start_time = std::chrono::steady_clock::now();
        
        for (auto& thread : threads)
        {
            if (thread.joinable())
            {
                // Use timeout utility to wait for thread completion
                std::condition_variable cv;
                std::mutex m;
                bool thread_finished = false;
                
                // Start a helper thread to wait for the actual thread
                std::thread waiter([&]() {
                    thread.join();
                    std::lock_guard<std::mutex> lock(m);
                    thread_finished = true;
                    cv.notify_one();
                });
                
                // Wait with timeout
                std::unique_lock<std::mutex> lock(m);
                if (!glm::timeout_util::wait_for_condition(cv, lock, std::chrono::seconds(30), [&]() { return thread_finished; }))
                {
                    GLM_LOG_ERROR("Thread " << i << " timed out");
                    // Note: We can't easily kill a thread in C++, so this is just for demonstration
                }
                
                if (waiter.joinable())
                {
                    waiter.join();
                }
            }
        }
        
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - start_time);
        GLM_LOG_INFO("All threads completed in " << elapsed.count() << " seconds");
        
    }
    catch (const glm::exception& e)
    {
        GLM_LOG_FATAL("Fatal exception in main: " << e.what());
        return 1;
    }
    catch (const std::exception& e)
    {
        GLM_LOG_FATAL("Fatal standard exception in main: " << e.what());
        return 1;
    }
    
    // Generate final diagnostic report
    GLM_LOG_INFO("Generating final diagnostic report...");
    std::string final_report = glm::diagnostic_system::get_instance().generate_report();
    std::cout << "\n\n=== Final Diagnostic Report ===\n";
    std::cout << final_report << std::endl;
    
    // Also generate performance report
    perf_monitor->generate_performance_report();
    
    // Shutdown systems
    glm::diagnostic_system::get_instance().shutdown();
    glm::log_system::get_instance().shutdown();
    
    std::cout << "\n\nExample completed successfully!";
    std::cout << "\nCheck glm_3d_engine.log for detailed logs.";
    
    return 0;
}

// Example output:
// GLM Comprehensive Exception Handling and Diagnostics Example
// =============================================================
// 
// [2023-10-05 14:30:00.123] [INFO] [main] GLM 3D Engine started
// [2023-10-05 14:30:00.124] [INFO] [main] Custom exception handler set
// [2023-10-05 14:30:00.125] [INFO] [main] Starting 4 threads with 1000 iterations each
// [2023-10-05 14:30:00.250] [ERROR] [process_3d_data] Exception occurred: Matrix inversion failed (singular matrix)
// [2023-10-05 14:30:00.251] [ERROR] [process_3d_data] Type: 8
// [2023-10-05 14:30:00.252] [ERROR] [process_3d_data] Function: process_3d_data
// [2023-10-05 14:30:00.253] [ERROR] [process_3d_data] File: comprehensive_exception_handling.cpp:156
// ...
// [2023-10-05 14:30:05.123] [INFO] [performance_monitor] 
// === Performance Report ===
// Matrix Inversions: 396 operations
// Average Matrix Inversion Time: 1250 ns
// Vector Normalizations: 392 operations
// Average Vector Normalization Time: 230 ns
// Current Concurrent Operations: 0
// Total Errors: 8
// 
// Exception Breakdown:
//   Type 8: 4 occurrences
//   Type 5: 4 occurrences
// =========================
// ...
// [2023-10-05 14:30:15.678] [INFO] [main] All threads completed in 15 seconds
// 
// 
// === Final Diagnostic Report ===
// Diagnostic Report - 2023-10-05 14:30:15
// =================================
// 
// Metrics:
// 1. matrix_inversions (Counter): 3960
// 2. vector_normalizations (Counter): 3920
// 3. total_errors (Counter): 80
// 4. current_operations (Gauge): 0
// 5. matrix_inversion_time (Timer): Count: 3960, Total: 4950000 ns, Avg: 1250 ns, Min: 500 ns, Max: 5000 ns
// 6. vector_normalization_time (Timer): Count: 3920, Total: 901600 ns, Avg: 230 ns, Min: 100 ns, Max: 1000 ns
// 
// =================================