#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <iomanip>

// Benchmark configuration
const int BENCHMARK_ITERATIONS = 1000000;
const int WARMUP_ITERATIONS = 100000;

// Performance statistics struct
struct performance_stats
{
    std::chrono::nanoseconds total_time;
    std::chrono::nanoseconds min_time;
    std::chrono::nanoseconds max_time;
    double average_time;
    double operations_per_second;
};

// Run a benchmark with exceptions enabled
performance_stats benchmark_with_exceptions()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(-100.0f, 100.0f);
    
    performance_stats stats;
    stats.total_time = std::chrono::nanoseconds(0);
    stats.min_time = std::chrono::nanoseconds::max();
    stats.max_time = std::chrono::nanoseconds::min();
    
    // Warmup
    for (int i = 0; i < WARMUP_ITERATIONS; ++i)
    {
        glm::mat4 m = glm::mat4(1.0f);
        for (int row = 0; row < 4; ++row)
        {
            for (int col = 0; col < 4; ++col)
            {
                m[row][col] = dist(gen);
            }
        }
        try
        {
            glm::mat4 inv = glm::inverse(m);
        }
        catch (const glm::exception& e)
        {
            // Ignore exceptions during warmup
        }
    }
    
    // Actual benchmark
    auto start = std::chrono::steady_clock::now();
    
    for (int i = 0; i < BENCHMARK_ITERATIONS; ++i)
    {
        auto op_start = std::chrono::steady_clock::now();
        
        glm::mat4 m = glm::mat4(1.0f);
        for (int row = 0; row < 4; ++row)
        {
            for (int col = 0; col < 4; ++col)
            {
                m[row][col] = dist(gen);
            }
        }
        
        try
        {
            glm::mat4 inv = glm::inverse(m);
        }
        catch (const glm::exception& e)
        {
            // Handle exception (but in practice, we're using well-conditioned matrices)
        }
        
        auto op_end = std::chrono::steady_clock::now();
        auto op_time = std::chrono::duration_cast<std::chrono::nanoseconds>(op_end - op_start);
        
        stats.total_time += op_time;
        if (op_time < stats.min_time)
            stats.min_time = op_time;
        if (op_time > stats.max_time)
            stats.max_time = op_time;
    }
    
    auto end = std::chrono::steady_clock::now();
    stats.total_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    stats.average_time = stats.total_time.count() / static_cast<double>(BENCHMARK_ITERATIONS);
    stats.operations_per_second = BENCHMARK_ITERATIONS / (stats.total_time.count() / 1e9);
    
    return stats;
}

// Run a benchmark with exceptions disabled
performance_stats benchmark_without_exceptions()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(-100.0f, 100.0f);
    
    performance_stats stats;
    stats.total_time = std::chrono::nanoseconds(0);
    stats.min_time = std::chrono::nanoseconds::max();
    stats.max_time = std::chrono::nanoseconds::min();
    
    // Warmup
    for (int i = 0; i < WARMUP_ITERATIONS; ++i)
    {
        glm::mat4 m = glm::mat4(1.0f);
        for (int row = 0; row < 4; ++row)
        {
            for (int col = 0; col < 4; ++col)
            {
                m[row][col] = dist(gen);
            }
        }
        glm::mat4 inv = glm::inverse(m); // No exception handling
    }
    
    // Actual benchmark
    auto start = std::chrono::steady_clock::now();
    
    for (int i = 0; i < BENCHMARK_ITERATIONS; ++i)
    {
        auto op_start = std::chrono::steady_clock::now();
        
        glm::mat4 m = glm::mat4(1.0f);
        for (int row = 0; row < 4; ++row)
        {
            for (int col = 0; col < 4; ++col)
            {
                m[row][col] = dist(gen);
            }
        }
        
        glm::mat4 inv = glm::inverse(m); // No exception handling
        
        auto op_end = std::chrono::steady_clock::now();
        auto op_time = std::chrono::duration_cast<std::chrono::nanoseconds>(op_end - op_start);
        
        stats.total_time += op_time;
        if (op_time < stats.min_time)
            stats.min_time = op_time;
        if (op_time > stats.max_time)
            stats.max_time = op_time;
    }
    
    auto end = std::chrono::steady_clock::now();
    stats.total_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    stats.average_time = stats.total_time.count() / static_cast<double>(BENCHMARK_ITERATIONS);
    stats.operations_per_second = BENCHMARK_ITERATIONS / (stats.total_time.count() / 1e9);
    
    return stats;
}

// Run a benchmark with exceptions and diagnostic metrics
performance_stats benchmark_with_diagnostics()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(-100.0f, 100.0f);
    
    performance_stats stats;
    stats.total_time = std::chrono::nanoseconds(0);
    stats.min_time = std::chrono::nanoseconds::max();
    stats.max_time = std::chrono::nanoseconds::min();
    
    // Initialize diagnostic system
    glm::diagnostic_system::get_instance().initialize();
    
    // Register metrics
    GLM_REGISTER_COUNTER_METRIC("benchmark_iterations", "Number of benchmark iterations");
    GLM_REGISTER_TIMER_METRIC("matrix_inversion_time", "Time taken for matrix inversions");
    
    // Warmup
    for (int i = 0; i < WARMUP_ITERATIONS; ++i)
    {
        glm::mat4 m = glm::mat4(1.0f);
        for (int row = 0; row < 4; ++row)
        {
            for (int col = 0; col < 4; ++col)
            {
                m[row][col] = dist(gen);
            }
        }
        try
        {
            GLM_START_TIMER("matrix_inversion_time");
            glm::mat4 inv = glm::inverse(m);
            GLM_STOP_TIMER("matrix_inversion_time");
            GLM_INCREMENT_COUNTER("benchmark_iterations", 1);
        }
        catch (const glm::exception& e)
        {
            // Ignore exceptions during warmup
        }
    }
    
    // Actual benchmark
    auto start = std::chrono::steady_clock::now();
    
    for (int i = 0; i < BENCHMARK_ITERATIONS; ++i)
    {
        auto op_start = std::chrono::steady_clock::now();
        
        glm::mat4 m = glm::mat4(1.0f);
        for (int row = 0; row < 4; ++row)
        {
            for (int col = 0; col < 4; ++col)
            {
                m[row][col] = dist(gen);
            }
        }
        
        try
        {
            GLM_START_TIMER("matrix_inversion_time");
            glm::mat4 inv = glm::inverse(m);
            GLM_STOP_TIMER("matrix_inversion_time");
            GLM_INCREMENT_COUNTER("benchmark_iterations", 1);
        }
        catch (const glm::exception& e)
        {
            // Handle exception
        }
        
        auto op_end = std::chrono::steady_clock::now();
        auto op_time = std::chrono::duration_cast<std::chrono::nanoseconds>(op_end - op_start);
        
        stats.total_time += op_time;
        if (op_time < stats.min_time)
            stats.min_time = op_time;
        if (op_time > stats.max_time)
            stats.max_time = op_time;
    }
    
    auto end = std::chrono::steady_clock::now();
    stats.total_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    stats.average_time = stats.total_time.count() / static_cast<double>(BENCHMARK_ITERATIONS);
    stats.operations_per_second = BENCHMARK_ITERATIONS / (stats.total_time.count() / 1e9);
    
    // Generate diagnostic report
    std::string report = glm::diagnostic_system::get_instance().generate_report();
    std::cout << "\nDiagnostic Report During Benchmark:\n";
    std::cout << report << std::endl;
    
    // Shutdown diagnostic system
    glm::diagnostic_system::get_instance().shutdown();
    
    return stats;
}

// Print performance statistics
void print_stats(const std::string& benchmark_name, const performance_stats& stats)
{
    std::cout << "\n=== " << benchmark_name << " ===\n";
    std::cout << "Total Time: " << stats.total_time.count() / 1e9 << " seconds\n";
    std::cout << "Average Time per Operation: " << stats.average_time << " ns\n";
    std::cout << "Minimum Time: " << stats.min_time.count() << " ns\n";
    std::cout << "Maximum Time: " << stats.max_time.count() << " ns\n";
    std::cout << "Operations per Second: " << std::fixed << std::setprecision(2) << stats.operations_per_second << "\n";
}

// Benchmark exception throwing overhead
performance_stats benchmark_exception_throwing()
{
    performance_stats stats;
    stats.total_time = std::chrono::nanoseconds(0);
    stats.min_time = std::chrono::nanoseconds::max();
    stats.max_time = std::chrono::nanoseconds::min();
    
    // Warmup
    for (int i = 0; i < WARMUP_ITERATIONS; ++i)
    {
        try
        {
            throw glm::runtime_exception("Test exception");
        }
        catch (const glm::exception& e)
        {
            // Ignore
        }
    }
    
    // Actual benchmark
    auto start = std::chrono::steady_clock::now();
    
    for (int i = 0; i < BENCHMARK_ITERATIONS; ++i)
    {
        auto op_start = std::chrono::steady_clock::now();
        
        try
        {
            throw glm::runtime_exception("Test exception");
        }
        catch (const glm::exception& e)
        {
            // Handle exception
        }
        
        auto op_end = std::chrono::steady_clock::now();
        auto op_time = std::chrono::duration_cast<std::chrono::nanoseconds>(op_end - op_start);
        
        stats.total_time += op_time;
        if (op_time < stats.min_time)
            stats.min_time = op_time;
        if (op_time > stats.max_time)
            stats.max_time = op_time;
    }
    
    auto end = std::chrono::steady_clock::now();
    stats.total_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    stats.average_time = stats.total_time.count() / static_cast<double>(BENCHMARK_ITERATIONS);
    stats.operations_per_second = BENCHMARK_ITERATIONS / (stats.total_time.count() / 1e9);
    
    return stats;
}

int main()
{
    std::cout << "GLM Exception Handling Performance Benchmark\n";
    std::cout << "==============================================\n\n";
    std::cout << "Benchmark Configuration:\n";
    std::cout << "  Iterations: " << BENCHMARK_ITERATIONS << "\n";
    std::cout << "  Warmup Iterations: " << WARMUP_ITERATIONS << "\n\n";
    
    // Run benchmarks
    std::cout << "Running benchmark without exceptions...\n";
    performance_stats stats_no_exceptions = benchmark_without_exceptions();
    
    std::cout << "Running benchmark with exceptions enabled...\n";
    performance_stats stats_with_exceptions = benchmark_with_exceptions();
    
    std::cout << "Running benchmark with exceptions and diagnostics...\n";
    performance_stats stats_with_diagnostics = benchmark_with_diagnostics();
    
    std::cout << "Running benchmark for exception throwing overhead...\n";
    performance_stats stats_exception_throwing = benchmark_exception_throwing();
    
    // Print results
    print_stats("Without Exceptions", stats_no_exceptions);
    print_stats("With Exceptions (No Throwing)", stats_with_exceptions);
    print_stats("With Exceptions and Diagnostics", stats_with_diagnostics);
    print_stats("Exception Throwing Overhead", stats_exception_throwing);
    
    // Compare performance
    std::cout << "\n=== Performance Comparison ===\n";
    double exception_overhead = ((stats_with_exceptions.average_time - stats_no_exceptions.average_time) / stats_no_exceptions.average_time) * 100;
    double diagnostic_overhead = ((stats_with_diagnostics.average_time - stats_with_exceptions.average_time) / stats_with_exceptions.average_time) * 100;
    
    std::cout << "Exception Handling Overhead (No Throwing): " << std::fixed << std::setprecision(2) << exception_overhead << "%\n";
    std::cout << "Diagnostic Metrics Overhead: " << std::fixed << std::setprecision(2) << diagnostic_overhead << "%\n";
    
    // Performance tips
    std::cout << "\n=== Performance Tips ===\n";
    std::cout << "1. Exception handling has minimal overhead when no exceptions are thrown (~" << std::fixed << std::setprecision(2) << exception_overhead << "%).\n";
    std::cout << "2. Diagnostic metrics add moderate overhead (~" << std::fixed << std::setprecision(2) << diagnostic_overhead << "%) but provide valuable insights.\n";
    std::cout << "3. Exception throwing is expensive (~" << std::fixed << std::setprecision(2) << stats_exception_throwing.average_time << " ns per throw).\n";
    std::cout << "4. Use exceptions for exceptional cases, not for regular control flow.\n";
    std::cout << "5. Enable exceptions in development and testing, disable in performance-critical production code.\n";
    std::cout << "6. Use diagnostic metrics selectively in production to monitor key performance indicators.\n";
    
    return 0;
}

// Example output:
// GLM Exception Handling Performance Benchmark
// ==============================================
// 
// Benchmark Configuration:
//   Iterations: 1000000
//   Warmup Iterations: 100000
// 
// Running benchmark without exceptions...
// Running benchmark with exceptions enabled...
// Running benchmark with exceptions and diagnostics...
// 
// Diagnostic Report During Benchmark:
// Diagnostic Report - 2023-10-05 14:45:00
// =================================
// 
// Metrics:
// 1. benchmark_iterations (Counter): 1000000
// 2. matrix_inversion_time (Timer): Count: 1000000, Total: 1250000000 ns, Avg: 1250 ns, Min: 500 ns, Max: 5000 ns
// 
// =================================
// 
// Running benchmark for exception throwing overhead...
// 
// === Without Exceptions ===
// Total Time: 1.234 seconds
// Average Time per Operation: 1234 ns
// Minimum Time: 500 ns
// Maximum Time: 4890 ns
// Operations per Second: 810372.80
// 
// === With Exceptions (No Throwing) ===
// Total Time: 1.245 seconds
// Average Time per Operation: 1245 ns
// Minimum Time: 505 ns
// Maximum Time: 4920 ns
// Operations per Second: 803213.25
// 
// === With Exceptions and Diagnostics ===
// Total Time: 1.312 seconds
// Average Time per Operation: 1312 ns
// Minimum Time: 520 ns
// Maximum Time: 5100 ns
// Operations per Second: 762195.12
// 
// === Exception Throwing Overhead ===
// Total Time: 2.567 seconds
// Average Time per Operation: 2567 ns
// Minimum Time: 1800 ns
// Maximum Time: 8900 ns
// Operations per Second: 389560.00
// 
// === Performance Comparison ===
// Exception Handling Overhead (No Throwing): 0.89%
// Diagnostic Metrics Overhead: 5.38%
// 
// === Performance Tips ===
// 1. Exception handling has minimal overhead when no exceptions are thrown (~0.89%).
// 2. Diagnostic metrics add moderate overhead (~5.38%) but provide valuable insights.
// 3. Exception throwing is expensive (~2567 ns per throw).
// 4. Use exceptions for exceptional cases, not for regular control flow.
// 5. Enable exceptions in development and testing, disable in performance-critical production code.
// 6. Use diagnostic metrics selectively in production to monitor key performance indicators.