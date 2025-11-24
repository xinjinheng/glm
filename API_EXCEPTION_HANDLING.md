# GLM Exception Handling and Diagnostics API Documentation

This document provides detailed documentation for the GLM Exception Handling and Diagnostics Module API.

## Table of Contents

1. [Exception Handling](#exception-handling)
   - [Exception Base Class](#exception-base-class)
   - [Exception Types](#exception-types)
   - [Exception Context](#exception-context)
   - [Exception Callbacks](#exception-callbacks)

2. [Timeout Handling](#timeout-handling)
   - [Timeout Configuration](#timeout-configuration)
   - [Timeout Result](#timeout-result)
   - [Timeout Utility](#timeout-utility)

3. [Logging System](#logging-system)
   - [Log Levels](#log-levels)
   - [Log Output Targets](#log-output-targets)
   - [Log Format](#log-format)
   - [Log Configuration](#log-configuration)
   - [Log System Singleton](#log-system-singleton)
   - [Log Macros](#log-macros)

4. [Diagnostic Tools](#diagnostic-tools)
   - [Metric Types](#metric-types)
   - [Metric Base Class](#metric-base-class)
   - [Counter Metric](#counter-metric)
   - [Gauge Metric](#gauge-metric)
   - [Timer Metric](#timer-metric)
   - [Diagnostic Monitor](#diagnostic-monitor)
   - [Diagnostic System Singleton](#diagnostic-system-singleton)
   - [Diagnostic Macros](#diagnostic-macros)

## 1. Exception Handling

### Exception Base Class

```cpp
class GLM_FUNC_DECL exception : public std::exception
{
public:
    exception(const std::string& message, const exception_context& context = exception_context());
    
    const char* what() const noexcept override;
    const exception_context& context() const noexcept;
    virtual exception_type type() const noexcept;
};
```

**Description**: Base class for all GLM exceptions.

**Methods**:
- `exception(const std::string& message, const exception_context& context = exception_context())`: Constructor with message and optional context.
- `const char* what() const noexcept`: Returns the exception message.
- `const exception_context& context() const noexcept`: Returns the exception context.
- `virtual exception_type type() const noexcept`: Returns the exception type.

### Exception Types

```cpp
enum class exception_type
{
    null_pointer,          ///< Null pointer exception
    overflow,              ///< Numerical overflow exception
    underflow,             ///< Numerical underflow exception
    division_by_zero,      ///< Division by zero exception
    invalid_argument,      ///< Invalid argument exception
    out_of_bounds,         ///< Out of bounds exception
    illegal_memory_access, ///< Illegal memory access exception
    runtime_error,         ///< Generic runtime error
    timeout,               ///< Operation timeout exception
    io_error,              ///< Input/output error
    network_error          ///< Network error
};
```

**Description**: Enumeration of all GLM exception types.

**Exception Classes**:

```cpp
class null_pointer_exception : public exception;
class overflow_exception : public exception;
class underflow_exception : public exception;
class division_by_zero_exception : public exception;
class invalid_argument_exception : public exception;
class out_of_bounds_exception : public exception;
class illegal_memory_access_exception : public exception;
class runtime_exception : public exception;
class timeout_exception : public exception;
class io_error_exception : public exception;
class network_error_exception : public exception;
```

**Description**: Specific exception classes for each exception type.

### Exception Context

```cpp
struct exception_context
{
    std::string function_name;
    std::string file_name;
    int line_number;
    std::string operation_type;
    std::string timestamp;
    std::unordered_map<std::string, std::string> additional_info;
    
    exception_context();
    
    template<typename T>
    void add_info(const std::string& key, const T& value);
};
```

**Description**: Structure containing contextual information about an exception.

**Members**:
- `function_name`: Name of the function where the exception occurred.
- `file_name`: Name of the file where the exception occurred.
- `line_number`: Line number where the exception occurred.
- `operation_type`: Type of operation being performed.
- `timestamp`: Timestamp when the exception occurred.
- `additional_info`: Additional key-value pairs of information.

**Methods**:
- `exception_context()`: Default constructor.
- `template<typename T> void add_info(const std::string& key, const T& value)`: Adds additional information to the context.

### Exception Callbacks

```cpp
typedef std::function<void(const exception&, const exception_context&)> exception_callback;

GLM_FUNC_DECL void set_exception_callback(exception_callback callback);
GLM_FUNC_DECL exception_callback get_exception_callback();
GLM_FUNC_DECL void reset_exception_callback();
```

**Description**: Functions for managing exception callbacks.

**Methods**:
- `set_exception_callback(exception_callback callback)`: Sets the global exception callback.
- `get_exception_callback()`: Returns the current global exception callback.
- `reset_exception_callback()`: Resets the global exception callback to the default.

## 2. Timeout Handling

### Timeout Configuration

```cpp
struct timeout_config
{
    std::chrono::milliseconds timeout_duration;
    int max_retries;
    std::chrono::milliseconds retry_delay;
    bool enable_timeout;
    bool enable_retries;
    
    timeout_config();
};
```

**Description**: Structure for configuring timeout and retry behavior.

**Members**:
- `timeout_duration`: Maximum time to wait for an operation (default: 5 seconds).
- `max_retries`: Maximum number of retries for failed operations (default: 3).
- `retry_delay`: Delay between retries (default: 1 second).
- `enable_timeout`: Enable/disable timeout functionality (default: true).
- `enable_retries`: Enable/disable retry functionality (default: true).

**Methods**:
- `timeout_config()`: Default constructor with default values.

### Timeout Result

```cpp
enum class timeout_result
{
    success,        ///< Operation succeeded
    timeout,        ///< Operation timed out
    failed,         ///< Operation failed without timeout
    retry_limit     ///< Maximum retry limit reached
};
```

**Description**: Enumeration of possible timeout results.

### Timeout Utility

```cpp
class GLM_FUNC_DECL timeout_util
{
public:
    template<typename Func, typename... Args>
    static timeout_result execute_with_timeout(const timeout_config& config,
                                              Func&& func,
                                              Args&&... args);
    
    template<typename Func, typename... Args>
    static std::pair<timeout_result, decltype(std::declval<Func>()(std::declval<Args>()...))>
    execute_with_timeout_result(const timeout_config& config,
                               Func&& func,
                               Args&&... args);
    
    static bool is_timeout(const std::chrono::steady_clock::time_point& start_time,
                          const std::chrono::milliseconds& timeout_duration);
    
    template<typename Predicate>
    static bool wait_for_condition(std::condition_variable& cv,
                                  std::unique_lock<std::mutex>& lock,
                                  const std::chrono::milliseconds& timeout_duration,
                                  Predicate predicate);
};
```

**Description**: Utility class for timeout handling.

**Methods**:
- `execute_with_timeout(const timeout_config& config, Func&& func, Args&&... args)`: Executes a function with timeout and retry logic.
- `execute_with_timeout_result(const timeout_config& config, Func&& func, Args&&... args)`: Executes a function with timeout and returns the result.
- `is_timeout(const std::chrono::steady_clock::time_point& start_time, const std::chrono::milliseconds& timeout_duration)`: Checks if a timeout has occurred.
- `wait_for_condition(std::condition_variable& cv, std::unique_lock<std::mutex>& lock, const std::chrono::milliseconds& timeout_duration, Predicate predicate)`: Waits for a condition with timeout.

## 3. Logging System

### Log Levels

```cpp
enum class log_level
{
    debug,   ///< Debug messages
    info,    ///< Informational messages
    warn,    ///< Warning messages
    error,   ///< Error messages
    fatal    ///< Fatal error messages
};
```

**Description**: Enumeration of log levels.

### Log Output Targets

```cpp
enum class log_output
{
    console, ///< Log to console
    file,    ///< Log to file
    both     ///< Log to both console and file
};
```

**Description**: Enumeration of log output targets.

### Log Format

```cpp
enum class log_format
{
    simple,   ///< Simple log format
    detailed  ///< Detailed log format with more context
};
```

**Description**: Enumeration of log formats.

### Log Configuration

```cpp
struct log_config
{
    log_level level;
    log_output output_target;
    std::string log_file;
    size_t max_file_size;
    int max_backup_files;
    log_format format;
    
    log_config();
};
```

**Description**: Structure for configuring the logging system.

**Members**:
- `level`: Minimum log level to output (default: INFO).
- `output_target`: Where to send log messages (default: console).
- `log_file`: Path to log file (default: "glm.log").
- `max_file_size`: Maximum size of log file before rotation (default: 1MB).
- `max_backup_files`: Maximum number of backup log files to keep (default: 5).
- `format`: Log format (default: detailed).

**Methods**:
- `log_config()`: Default constructor with default values.

### Log System Singleton

```cpp
class GLM_FUNC_DECL log_system
{
public:
    static log_system& get_instance();
    
    void initialize(const log_config& config = log_config());
    void shutdown();
    
    void log(log_level level, const std::string& message,
            const std::string& file = "", int line = 0,
            const std::string& function = "");
    
    void log_with_context(log_level level, const std::string& message,
                        const exception_context& context);
    
    void set_formatter(log_formatter formatter);
    log_level get_level() const noexcept;
    void set_level(log_level level) noexcept;
    
private:
    log_system();
    ~log_system();
    
    // Delete copy constructor and assignment operator
    log_system(const log_system&) = delete;
    log_system& operator=(const log_system&) = delete;
    
    // Implementation details
    struct impl;
    std::unique_ptr<impl> pimpl;
};
```

**Description**: Singleton class for the logging system.

**Methods**:
- `static log_system& get_instance()`: Returns the singleton instance.
- `void initialize(const log_config& config = log_config())`: Initializes the logging system.
- `void shutdown()`: Shuts down the logging system.
- `void log(log_level level, const std::string& message, const std::string& file = "", int line = 0, const std::string& function = "")`: Logs a message.
- `void log_with_context(log_level level, const std::string& message, const exception_context& context)`: Logs a message with context.
- `void set_formatter(log_formatter formatter)`: Sets a custom log formatter.
- `log_level get_level() const noexcept`: Returns the current log level.
- `void set_level(log_level level) noexcept`: Sets the log level.

### Log Macros

```cpp
#define GLM_LOG_DEBUG(message) \
    glm::log_system::get_instance().log(glm::log_level::debug, message, __FILE__, __LINE__, __FUNCTION__)

#define GLM_LOG_INFO(message) \
    glm::log_system::get_instance().log(glm::log_level::info, message, __FILE__, __LINE__, __FUNCTION__)

#define GLM_LOG_WARN(message) \
    glm::log_system::get_instance().log(glm::log_level::warn, message, __FILE__, __LINE__, __FUNCTION__)

#define GLM_LOG_ERROR(message) \
    glm::log_system::get_instance().log(glm::log_level::error, message, __FILE__, __LINE__, __FUNCTION__)

#define GLM_LOG_FATAL(message) \
    glm::log_system::get_instance().log(glm::log_level::fatal, message, __FILE__, __LINE__, __FUNCTION__)

#define GLM_LOG_WITH_CONTEXT(level, message, context) \
    glm::log_system::get_instance().log_with_context(level, message, context)
```

**Description**: Macros for convenient logging with automatic file, line, and function information.

## 4. Diagnostic Tools

### Metric Types

```cpp
enum class metric_type
{
    counter, ///< Counter metric (monotonically increasing)
    gauge,   ///< Gauge metric (can increase or decrease)
    timer    ///< Timer metric (measures time durations)
};
```

**Description**: Enumeration of metric types.

### Metric Base Class

```cpp
class GLM_FUNC_DECL metric
{
public:
    metric(const std::string& name, const std::string& description = "");
    virtual ~metric() = default;
    
    const std::string& name() const noexcept;
    const std::string& description() const noexcept;
    virtual metric_type type() const noexcept = 0;
    virtual std::string to_string() const = 0;
    
protected:
    std::string name_;
    std::string description_;
};
```

**Description**: Base class for all metrics.

**Methods**:
- `metric(const std::string& name, const std::string& description = "")`: Constructor with name and optional description.
- `const std::string& name() const noexcept`: Returns the metric name.
- `const std::string& description() const noexcept`: Returns the metric description.
- `virtual metric_type type() const noexcept`: Returns the metric type.
- `virtual std::string to_string() const`: Returns a string representation of the metric.

### Counter Metric

```cpp
class GLM_FUNC_DECL counter_metric : public metric
{
public:
    counter_metric(const std::string& name, const std::string& description = "");
    
    void increment(uint64_t value = 1);
    uint64_t get_value() const noexcept;
    
    metric_type type() const noexcept override;
    std::string to_string() const override;
    
private:
    std::atomic<uint64_t> value_;
};
```

**Description**: Counter metric that monotonically increases.

**Methods**:
- `counter_metric(const std::string& name, const std::string& description = "")`: Constructor.
- `void increment(uint64_t value = 1)`: Increments the counter by the given value.
- `uint64_t get_value() const noexcept`: Returns the current counter value.

### Gauge Metric

```cpp
class GLM_FUNC_DECL gauge_metric : public metric
{
public:
    gauge_metric(const std::string& name, const std::string& description = "");
    
    void set(double value);
    void increment(double value = 1.0);
    void decrement(double value = 1.0);
    double get_value() const noexcept;
    
    metric_type type() const noexcept override;
    std::string to_string() const override;
    
private:
    std::atomic<double> value_;
};
```

**Description**: Gauge metric that can increase or decrease.

**Methods**:
- `gauge_metric(const std::string& name, const std::string& description = "")`: Constructor.
- `void set(double value)`: Sets the gauge to the given value.
- `void increment(double value = 1.0)`: Increments the gauge by the given value.
- `void decrement(double value = 1.0)`: Decrements the gauge by the given value.
- `double get_value() const noexcept`: Returns the current gauge value.

### Timer Metric

```cpp
class GLM_FUNC_DECL timer_metric : public metric
{
public:
    timer_metric(const std::string& name, const std::string& description = "");
    
    void start();
    void stop();
    void record_duration(std::chrono::nanoseconds duration);
    
    uint64_t get_count() const noexcept;
    std::chrono::nanoseconds get_total_duration() const noexcept;
    std::chrono::nanoseconds get_average_duration() const noexcept;
    std::chrono::nanoseconds get_min_duration() const noexcept;
    std::chrono::nanoseconds get_max_duration() const noexcept;
    
    metric_type type() const noexcept override;
    std::string to_string() const override;
    
private:
    std::atomic<uint64_t> count_;
    std::atomic<uint64_t> total_duration_; // In nanoseconds
    std::atomic<uint64_t> min_duration_;   // In nanoseconds
    std::atomic<uint64_t> max_duration_;   // In nanoseconds
};
```

**Description**: Timer metric that measures time durations.

**Methods**:
- `timer_metric(const std::string& name, const std::string& description = "")`: Constructor.
- `void start()`: Starts the timer.
- `void stop()`: Stops the timer and records the duration.
- `void record_duration(std::chrono::nanoseconds duration)`: Records a duration directly.
- `uint64_t get_count() const noexcept`: Returns the number of timer events.
- `std::chrono::nanoseconds get_total_duration() const noexcept`: Returns the total duration of all timer events.
- `std::chrono::nanoseconds get_average_duration() const noexcept`: Returns the average duration of timer events.
- `std::chrono::nanoseconds get_min_duration() const noexcept`: Returns the minimum duration of timer events.
- `std::chrono::nanoseconds get_max_duration() const noexcept`: Returns the maximum duration of timer events.

### Diagnostic Monitor

```cpp
class GLM_FUNC_DECL diagnostic_monitor
{
public:
    virtual ~diagnostic_monitor() = default;
    
    virtual void on_metric_updated(const std::string& metric_name,
                                  const metric& metric,
                                  const std::string& context = "") = 0;
    
    virtual void on_exception_occurred(const exception& e,
                                      const exception_context& context) = 0;
    
    virtual void on_report_generated(const std::string& report) = 0;
};
```

**Description**: Abstract base class for diagnostic monitors.

**Methods**:
- `virtual void on_metric_updated(const std::string& metric_name, const metric& metric, const std::string& context = "")`: Called when a metric is updated.
- `virtual void on_exception_occurred(const exception& e, const exception_context& context)`: Called when an exception occurs.
- `virtual void on_report_generated(const std::string& report)`: Called when a diagnostic report is generated.

### Diagnostic System Singleton

```cpp
class GLM_FUNC_DECL diagnostic_system
{
public:
    static diagnostic_system& get_instance();
    
    void initialize();
    void shutdown();
    
    void register_metric(std::shared_ptr<metric> metric);
    void unregister_metric(const std::string& name);
    
    template<typename T, typename... Args>
    void register_metric(const std::string& name, Args&&... args);
    
    metric* get_metric(const std::string& name) const;
    
    template<typename T>
    T* get_metric_as(const std::string& name) const;
    
    void update_metric(const std::string& name, std::function<void(metric&)> updater,
                      const std::string& context = "");
    
    void add_monitor(std::shared_ptr<diagnostic_monitor> monitor);
    void remove_monitor(std::shared_ptr<diagnostic_monitor> monitor);
    
    std::string generate_report() const;
    void log_report() const;
    
private:
    diagnostic_system();
    ~diagnostic_system();
    
    // Delete copy constructor and assignment operator
    diagnostic_system(const diagnostic_system&) = delete;
    diagnostic_system& operator=(const diagnostic_system&) = delete;
    
    // Implementation details
    struct impl;
    std::unique_ptr<impl> pimpl;
};
```

**Description**: Singleton class for the diagnostic system.

**Methods**:
- `static diagnostic_system& get_instance()`: Returns the singleton instance.
- `void initialize()`: Initializes the diagnostic system.
- `void shutdown()`: Shuts down the diagnostic system.
- `void register_metric(std::shared_ptr<metric> metric)`: Registers a metric.
- `void unregister_metric(const std::string& name)`: Unregisters a metric.
- `template<typename T, typename... Args> void register_metric(const std::string& name, Args&&... args)`: Registers a metric of a specific type.
- `metric* get_metric(const std::string& name) const`: Returns a metric by name.
- `template<typename T> T* get_metric_as(const std::string& name) const`: Returns a metric by name cast to a specific type.
- `void update_metric(const std::string& name, std::function<void(metric&)> updater, const std::string& context = "")`: Updates a metric with a custom updater function.
- `void add_monitor(std::shared_ptr<diagnostic_monitor> monitor)`: Adds a diagnostic monitor.
- `void remove_monitor(std::shared_ptr<diagnostic_monitor> monitor)`: Removes a diagnostic monitor.
- `std::string generate_report() const`: Generates a diagnostic report.
- `void log_report() const`: Logs the diagnostic report.

### Diagnostic Macros

```cpp
#define GLM_REGISTER_METRIC(type, name, ...) \
    glm::diagnostic_system::get_instance().register_metric<type>(name, ##__VA_ARGS__)

#define GLM_REGISTER_COUNTER_METRIC(name, ...) \
    GLM_REGISTER_METRIC(glm::counter_metric, name, ##__VA_ARGS__)

#define GLM_REGISTER_GAUGE_METRIC(name, ...) \
    GLM_REGISTER_METRIC(glm::gauge_metric, name, ##__VA_ARGS__)

#define GLM_REGISTER_TIMER_METRIC(name, ...) \
    GLM_REGISTER_METRIC(glm::timer_metric, name, ##__VA_ARGS__)

#define GLM_GET_METRIC(name) \
    glm::diagnostic_system::get_instance().get_metric(name)

#define GLM_GET_METRIC_AS(type, name) \
    glm::diagnostic_system::get_instance().get_metric_as<type>(name)

#define GLM_INCREMENT_COUNTER(name, value) \
    do { \
        auto metric = GLM_GET_METRIC_AS(glm::counter_metric, name); \
        if (metric) metric->increment(value); \
    } while (0)

#define GLM_SET_GAUGE(name, value) \
    do { \
        auto metric = GLM_GET_METRIC_AS(glm::gauge_metric, name); \
        if (metric) metric->set(value); \
    } while (0)

#define GLM_START_TIMER(name) \
    do { \
        auto metric = GLM_GET_METRIC_AS(glm::timer_metric, name); \
        if (metric) metric->start(); \
    } while (0)

#define GLM_STOP_TIMER(name) \
    do { \
        auto metric = GLM_GET_METRIC_AS(glm::timer_metric, name); \
        if (metric) metric->stop(); \
    } while (0)
```

**Description**: Macros for convenient diagnostic metric management.