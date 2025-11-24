#include "../exception.hpp"
#include <mutex>

namespace glm
{
    namespace detail
    {
        static exception_callback g_exception_callback;
        static std::mutex g_exception_callback_mutex;
    }

    void set_exception_callback(exception_callback callback)
    {
        std::lock_guard<std::mutex> lock(detail::g_exception_callback_mutex);
        detail::g_exception_callback = std::move(callback);
    }

    exception_callback get_exception_callback()
    {
        std::lock_guard<std::mutex> lock(detail::g_exception_callback_mutex);
        return detail::g_exception_callback;
    }

    void reset_exception_callback()
    {
        std::lock_guard<std::mutex> lock(detail::g_exception_callback_mutex);
        detail::g_exception_callback = nullptr;
    }
}