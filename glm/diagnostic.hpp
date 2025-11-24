#pragma once

#include "exception.hpp"
#include "log.hpp"
#include <vector>
#include <string>
#include <functional>
#include <chrono>
#include <memory>
#include <unordered_map>

namespace glm
{
    /// @defgroup diagnostic Diagnostic tools
    /// @brief Runtime diagnostic and monitoring functionality
    /// @ingroup core

    /// @addtogroup diagnostic
    /// @{

    /// Diagnostic metric type
    enum class metric_type
    {
        counter,    ///< Cumulative counter
        gauge,      ///< Current value gauge
        timer       ///< Timing metric
    };

    /// Diagnostic metric
    class GLM_FUNC_DECL diagnostic_metric
    {
    public:
        diagnostic_metric(const std::string& name,
                         const std::string& description,
                         metric_type type)
            : m_name(name)
            , m_description(description)
            , m_type(type)
        {}

        virtual ~diagnostic_metric() = default;

        /// Get the metric name
        const std::string& name() const noexcept
        { return m_name; }

        /// Get the metric description
        const std::string& description() const noexcept
        { return m_description; }

        /// Get the metric type
        metric_type type() const noexcept
        { return m_type; }

        /// Reset the metric
        virtual void reset() = 0;

        /// Get the metric value as a string
        virtual std::string to_string() const = 0;

    protected:
        std::string m_name;
        std::string m_description;
        metric_type m_type;
    };

    /// Counter metric
    class GLM_FUNC_DECL counter_metric : public diagnostic_metric
    {
    public:
        counter_metric(const std::string& name,
                      const std::string& description)
            : diagnostic_metric(name, description, metric_type::counter)
            , m_value(0)
        {}

        /// Increment the counter
        void increment(uint64_t value = 1)
        { m_value += value; }

        /// Get the current value
        uint64_t value() const noexcept
        { return m_value; }

        void reset() override
        { m_value = 0; }

        std::string to_string() const override
        { return std::to_string(m_value); }

    private:
        uint64_t m_value;
    };

    /// Gauge metric
    class GLM_FUNC_DECL gauge_metric : public diagnostic_metric
    {
    public:
        gauge_metric(const std::string& name,
                    const std::string& description)
            : diagnostic_metric(name, description, metric_type::gauge)
            , m_value(0.0)
        {}

        /// Set the gauge value
        void set(double value)
        { m_value = value; }

        /// Get the current value
        double value() const noexcept
        { return m_value; }

        void reset() override
        { m_value = 0.0; }

        std::string to_string() const override
        { return std::to_string(m_value); }

    private:
        double m_value;
    };

    /// Timer metric
    class GLM_FUNC_DECL timer_metric : public diagnostic_metric
    {
    public:
        timer_metric(const std::string& name,
                    const std::string& description)
            : diagnostic_metric(name, description, metric_type::timer)
            , m_total_time(0)
            , m_min_time(std::numeric_limits<uint64_t>::max())
            , m_max_time(0)
            , m_count(0)
        {}

        /// Start a new timing session
        void start()
        { m_start_time = std::chrono::high_resolution_clock::now(); }

        /// Stop the current timing session and record the time
        void stop()
        {
            auto end_time = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - m_start_time);
            uint64_t ns = duration.count();
            
            m_total_time += ns;
            m_min_time = std::min(m_min_time, ns);
            m_max_time = std::max(m_max_time, ns);
            m_count++;
        }

        /// Get the total time in nanoseconds
        uint64_t total_time() const noexcept
        { return m_total_time; }

        /// Get the minimum time in nanoseconds
        uint64_t min_time() const noexcept
        { return m_min_time; }

        /// Get the maximum time in nanoseconds
        uint64_t max_time() const noexcept
        { return m_max_time; }

        /// Get the number of timing sessions
        uint64_t count() const noexcept
        { return m_count; }

        /// Get the average time in nanoseconds
        double average_time() const noexcept
        { return m_count > 0 ? static_cast<double>(m_total_time) / m_count : 0.0; }

        void reset() override
        {
            m_total_time = 0;
            m_min_time = std::numeric_limits<uint64_t>::max();
            m_max_time = 0;
            m_count = 0;
        }

        std::string to_string() const override
        {
            std::ostringstream oss;
            oss << "count: " << m_count
                << ", total: " << m_total_time << "ns"
                << ", avg: " << average_time() << "ns"
                << ", min: " << m_min_time << "ns"
                << ", max: " << m_max_time << "ns";
            return oss.str();
        }

    private:
        std::chrono::high_resolution_clock::time_point m_start_time;
        uint64_t m_total_time;
        uint64_t m_min_time;
        uint64_t m_max_time;
        uint64_t m_count;
    };

    /// Diagnostic monitor interface
    class GLM_FUNC_DECL diagnostic_monitor
    {
    public:
        virtual ~diagnostic_monitor() = default;
        virtual void on_metric_update(const diagnostic_metric& metric) = 0;
        virtual void on_diagnostic_report(const std::string& report) = 0;
    };

    /// Diagnostic system singleton
    class GLM_FUNC_DECL diagnostic_system
    {
    public:
        /// Get the singleton instance
        static diagnostic_system& instance();

        /// Initialize the diagnostic system
        void initialize(bool enabled = true);

        /// Shutdown the diagnostic system
        void shutdown();

        /// Enable/disable the diagnostic system
        void enable(bool enabled);

        /// Check if the diagnostic system is enabled
        bool is_enabled() const noexcept;

        /// Register a metric
        void register_metric(std::unique_ptr<diagnostic_metric> metric);

        /// Get a metric by name
        diagnostic_metric* get_metric(const std::string& name);

        /// Register a monitor
        void register_monitor(std::shared_ptr<diagnostic_monitor> monitor);

        /// Unregister a monitor
        void unregister_monitor(std::shared_ptr<diagnostic_monitor> monitor);

        /// Update a metric
        void update_metric(const std::string& name, std::function<void(diagnostic_metric*)> updater);

        /// Generate a diagnostic report
        std::string generate_report() const;

        /// Log a diagnostic report
        void log_report();

    private:
        diagnostic_system();
        ~diagnostic_system();

        diagnostic_system(const diagnostic_system&) = delete;
        diagnostic_system& operator=(const diagnostic_system&) = delete;

        void notify_monitors(const diagnostic_metric& metric);
        void notify_monitors(const std::string& report);

        bool m_enabled;
        std::unordered_map<std::string, std::unique_ptr<diagnostic_metric>> m_metrics;
        std::vector<std::weak_ptr<diagnostic_monitor>> m_monitors;
        std::mutex m_mutex;
    };

    /// @} 

    /// @defgroup diagnostic_macros Diagnostic macros
    /// @brief Macros for diagnostic purposes
    /// @ingroup diagnostic

    /// @addtogroup diagnostic_macros
    /// @{

    /// Check if diagnostics are enabled
    #define GLM_DIAGNOSTICS_ENABLED() (glm::diagnostic_system::instance().is_enabled())

    /// Register a counter metric
    #define GLM_REGISTER_COUNTER(name, description) \
        do \
        { \
            glm::diagnostic_system::instance().register_metric( \
                std::make_unique<glm::counter_metric>(name, description)); \
        } while (false)

    /// Register a gauge metric
    #define GLM_REGISTER_GAUGE(name, description) \
        do \
        { \
            glm::diagnostic_system::instance().register_metric( \
                std::make_unique<glm::gauge_metric>(name, description)); \
        } while (false)

    /// Register a timer metric
    #define GLM_REGISTER_TIMER(name, description) \
        do \
        { \
            glm::diagnostic_system::instance().register_metric( \
                std::make_unique<glm::timer_metric>(name, description)); \
        } while (false)

    /// Increment a counter metric
    #define GLM_INCREMENT_COUNTER(name, value) \
        do \
        { \
            if (GLM_DIAGNOSTICS_ENABLED()) \
            { \
                glm::diagnostic_system::instance().update_metric(name, [value](glm::diagnostic_metric* metric) \
                { \
                    if (auto counter = dynamic_cast<glm::counter_metric*>(metric)) \
                        counter->increment(value); \
                }); \
            } \
        } while (false)

    /// Set a gauge metric
    #define GLM_SET_GAUGE(name, value) \
        do \
        { \
            if (GLM_DIAGNOSTICS_ENABLED()) \
            { \
                glm::diagnostic_system::instance().update_metric(name, [value](glm::diagnostic_metric* metric) \
                { \
                    if (auto gauge = dynamic_cast<glm::gauge_metric*>(metric)) \
                        gauge->set(value); \
                }); \
            } \
        } while (false)

    /// Start a timer metric
    #define GLM_START_TIMER(name) \
        do \
        { \
            if (GLM_DIAGNOSTICS_ENABLED()) \
            { \
                glm::diagnostic_system::instance().update_metric(name, [](glm::diagnostic_metric* metric) \
                { \
                    if (auto timer = dynamic_cast<glm::timer_metric*>(metric)) \
                        timer->start(); \
                }); \
            } \
        } while (false)

    /// Stop a timer metric
    #define GLM_STOP_TIMER(name) \
        do \
        { \
            if (GLM_DIAGNOSTICS_ENABLED()) \
            { \
                glm::diagnostic_system::instance().update_metric(name, [](glm::diagnostic_metric* metric) \
                { \
                    if (auto timer = dynamic_cast<glm::timer_metric*>(metric)) \
                        timer->stop(); \
                }); \
            } \
        } while (false)

    /// @} 
} // namespace glm