#include "../exception.hpp"
#include <mutex>

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#pragma comment(lib, "psapi.lib")
#else
#include <unistd.h>
#include <sys/resource.h>
#include <sys/sysinfo.h>
#endif


    namespace detail
    {
        #ifdef _WIN32
        static FILETIME last_idle_time;
        static FILETIME last_kernel_time;
        static FILETIME last_user_time;
        static std::mutex g_cpu_mutex;
        #endif
    }

    double get_cpu_usage()
    {
        #ifdef _WIN32
        std::lock_guard<std::mutex> lock(detail::g_cpu_mutex);
        
        FILETIME idle_time, kernel_time, user_time;
        if (!GetSystemTimes(&idle_time, &kernel_time, &user_time))
            return 0.0;
        
        ULONGLONG idle = ((ULONGLONG)idle_time.dwHighDateTime << 32) + idle_time.dwLowDateTime;
        ULONGLONG kernel = ((ULONGLONG)kernel_time.dwHighDateTime << 32) + kernel_time.dwLowDateTime;
        ULONGLONG user = ((ULONGLONG)user_time.dwHighDateTime << 32) + user_time.dwLowDateTime;
        
        ULONGLONG idle_diff = idle - ((ULONGLONG)detail::last_idle_time.dwHighDateTime << 32) - detail::last_idle_time.dwLowDateTime;
        ULONGLONG kernel_diff = kernel - ((ULONGLONG)detail::last_kernel_time.dwHighDateTime << 32) - detail::last_kernel_time.dwLowDateTime;
        ULONGLONG user_diff = user - ((ULONGLONG)detail::last_user_time.dwHighDateTime << 32) - detail::last_user_time.dwLowDateTime;
        
        ULONGLONG total_diff = kernel_diff + user_diff;
        if (total_diff == 0)
            return 0.0;
        
        double cpu_usage = (1.0 - (double)idle_diff / total_diff) * 100.0;
        
        detail::last_idle_time = idle_time;
        detail::last_kernel_time = kernel_time;
        detail::last_user_time = user_time;
        
        return cpu_usage;
        #else
        // Linux implementation (approximate)
        struct sysinfo info;
        if (sysinfo(&info) != 0)
            return 0.0;
        
        long double total_time = info.uptime;
        long double idle_time = info.idle;
        
        static long double last_total_time = 0.0;
        static long double last_idle_time = 0.0;
        
        long double total_diff = total_time - last_total_time;
        long double idle_diff = idle_time - last_idle_time;
        
        if (total_diff == 0)
            return 0.0;
        
        double cpu_usage = (1.0 - (double)idle_diff / total_diff) * 100.0;
        
        last_total_time = total_time;
        last_idle_time = idle_time;
        
        return cpu_usage;
        #endif
    }

    size_t get_memory_usage()
    {
        #ifdef _WIN32
        PROCESS_MEMORY_COUNTERS_EX pmc;
        if (GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc)))
            return pmc.PrivateUsage;
        else
            return 0;
        #else
        struct rusage usage;
        if (getrusage(RUSAGE_SELF, &usage) == 0)
            return usage.ru_maxrss * 1024; // Convert from kilobytes to bytes
        else
            return 0;
        #endif
    }

namespace glm
{
    namespace detail
    {
        static exception_callback g_exception_callback;
        static std::mutex g_exception_callback_mutex;

        static timeout_config g_default_timeout_config;
        static std::mutex g_default_timeout_config_mutex;

        static log_callback g_log_callback;
        static std::mutex g_log_callback_mutex;
        static log_level g_log_level = log_level::WARN;
        static std::mutex g_log_level_mutex;

        static diagnostic_callback g_diagnostic_callback;
        static std::mutex g_diagnostic_callback_mutex;
        static bool g_diagnostics_enabled = false;
        static std::mutex g_diagnostics_enabled_mutex;
    }

    void set_exception_callback(exception_callback callback)
    {
        std::lock_guard<std::mutex> lock(detail::g_exception_callback_mutex);
        detail::g_exception_callback = callback;
    }

    exception_callback get_exception_callback()
    {
        std::lock_guard<std::mutex> lock(detail::g_exception_callback_mutex);
        return detail::g_exception_callback;
    }

    void set_default_timeout_config(timeout_config config)
    {
        std::lock_guard<std::mutex> lock(detail::g_default_timeout_config_mutex);
        detail::g_default_timeout_config = config;
    }

    timeout_config get_default_timeout_config()
    {
        std::lock_guard<std::mutex> lock(detail::g_default_timeout_config_mutex);
        return detail::g_default_timeout_config;
    }

    void set_log_callback(log_callback callback)
    {
        std::lock_guard<std::mutex> lock(detail::g_log_callback_mutex);
        detail::g_log_callback = callback;
    }

    log_callback get_log_callback()
    {
        std::lock_guard<std::mutex> lock(detail::g_log_callback_mutex);
        return detail::g_log_callback;
    }

    void set_log_level(log_level level)
    {
        std::lock_guard<std::mutex> lock(detail::g_log_level_mutex);
        detail::g_log_level = level;
    }

    log_level get_log_level()
    {
        std::lock_guard<std::mutex> lock(detail::g_log_level_mutex);
        return detail::g_log_level;
    }

    void set_diagnostic_callback(diagnostic_callback callback)
    {
        std::lock_guard<std::mutex> lock(detail::g_diagnostic_callback_mutex);
        detail::g_diagnostic_callback = callback;
    }

    diagnostic_callback get_diagnostic_callback()
    {
        std::lock_guard<std::mutex> lock(detail::g_diagnostic_callback_mutex);
        return detail::g_diagnostic_callback;
    }

    void enable_diagnostics(bool enable)
    {
        std::lock_guard<std::mutex> lock(detail::g_diagnostics_enabled_mutex);
        detail::g_diagnostics_enabled = enable;
    }

    bool is_diagnostics_enabled()
    {
        std::lock_guard<std::mutex> lock(detail::g_diagnostics_enabled_mutex);
        return detail::g_diagnostics_enabled;
    }

} // namespace glm
