#include "../diagnostic.hpp"
#include <sstream>
#include <iomanip>
#include <algorithm>

namespace glm
{
    // Diagnostic system implementation
    diagnostic_system::diagnostic_system()
        : m_enabled(false)
    {}

    diagnostic_system::~diagnostic_system()
    {
        shutdown();
    }

    diagnostic_system& diagnostic_system::instance()
    {
        static diagnostic_system instance;
        return instance;
    }

    void diagnostic_system::initialize(bool enabled)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        m_enabled = enabled;
    }

    void diagnostic_system::shutdown()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        m_metrics.clear();
        m_monitors.clear();
        m_enabled = false;
    }

    void diagnostic_system::enable(bool enabled)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        m_enabled = enabled;
    }

    bool diagnostic_system::is_enabled() const noexcept
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        return m_enabled;
    }

    void diagnostic_system::register_metric(std::unique_ptr<diagnostic_metric> metric)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        if (metric)
        {
            m_metrics[metric->name()] = std::move(metric);
        }
    }

    diagnostic_metric* diagnostic_system::get_metric(const std::string& name)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        auto it = m_metrics.find(name);
        return it != m_metrics.end() ? it->second.get() : nullptr;
    }

    void diagnostic_system::register_monitor(std::shared_ptr<diagnostic_monitor> monitor)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        if (monitor)
        {
            m_monitors.push_back(monitor);
        }
    }

    void diagnostic_system::unregister_monitor(std::shared_ptr<diagnostic_monitor> monitor)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        m_monitors.erase(
            std::remove_if(m_monitors.begin(), m_monitors.end(),
                [&](const std::weak_ptr<diagnostic_monitor>& wp) {
                    return wp.expired() || wp.lock() == monitor;
                }),
            m_monitors.end());
    }

    void diagnostic_system::update_metric(const std::string& name, std::function<void(diagnostic_metric*)> updater)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        if (!m_enabled)
            return;
        
        auto it = m_metrics.find(name);
        if (it != m_metrics.end() && updater)
        {
            updater(it->second.get());
            notify_monitors(*it->second);
        }
    }

    std::string diagnostic_system::generate_report() const
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        std::ostringstream oss;
        oss << "GLM Diagnostic Report" << std::endl;
        oss << "=====================" << std::endl;
        oss << "Enabled: " << (m_enabled ? "Yes" : "No") << std::endl;
        oss << "Metrics: " << m_metrics.size() << std::endl;
        oss << std::endl;
        
        if (!m_metrics.empty())
        {
            oss << "Metric Details:" << std::endl;
            oss << "--------------" << std::endl;
            
            for (const auto& pair : m_metrics)
            {
                const diagnostic_metric& metric = *pair.second;
                
                oss << std::setw(30) << std::left << metric.name() << " | ";
                oss << std::setw(10) << std::left;
                
                switch (metric.type())
                {
                case metric_type::counter:
                    oss << "Counter";
                    break;
                case metric_type::gauge:
                    oss << "Gauge";
                    break;
                case metric_type::timer:
                    oss << "Timer";
                    break;
                default:
                    oss << "Unknown";
                    break;
                }
                
                oss << " | " << metric.to_string() << std::endl;
                
                if (!metric.description().empty())
                {
                    oss << std::setw(44) << "" << "Description: " << metric.description() << std::endl;
                }
                
                oss << std::endl;
            }
        }
        
        return oss.str();
    }

    void diagnostic_system::log_report()
    {
        std::string report = generate_report();
        GLM_LOG_INFO(report);
        notify_monitors(report);
    }

    void diagnostic_system::notify_monitors(const diagnostic_metric& metric)
    {
        // Remove expired monitors
        m_monitors.erase(
            std::remove_if(m_monitors.begin(), m_monitors.end(),
                [](const std::weak_ptr<diagnostic_monitor>& wp) {
                    return wp.expired();
                }),
            m_monitors.end());
        
        // Notify all active monitors
        for (const std::weak_ptr<diagnostic_monitor>& wp : m_monitors)
        {
            if (auto sp = wp.lock())
            {
                sp->on_metric_update(metric);
            }
        }
    }

    void diagnostic_system::notify_monitors(const std::string& report)
    {
        // Remove expired monitors
        m_monitors.erase(
            std::remove_if(m_monitors.begin(), m_monitors.end(),
                [](const std::weak_ptr<diagnostic_monitor>& wp) {
                    return wp.expired();
                }),
            m_monitors.end());
        
        // Notify all active monitors
        for (const std::weak_ptr<diagnostic_monitor>& wp : m_monitors)
        {
            if (auto sp = wp.lock())
            {
                sp->on_diagnostic_report(report);
            }
        }
    }
} // namespace glm