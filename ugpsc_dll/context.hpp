#pragma once

#include <string>
#include <mutex>

namespace context
{
    struct location_t
    {
        double latitude = 48.8566;
        double longitude = 2.3522;
        double altitude = 100.0;
        double accuracy = 10.0;
    };

    class c_location_ctx
    {
    public:
        c_location_ctx(const std::string& config_path,
            const std::string& log_path);

        location_t get_current_location() const;

        // Called on DLL_PROCESS_ATTACH and can be called again to hot-reload
        void load_config();
        void log_msg(const std::string& msg) const;

    private:
        std::string   config_path_;
        std::string   log_path_;

        mutable std::mutex location_mutex_;
        mutable std::mutex log_mutex_;

        location_t location_;
    };

    // Singleton — uses the same path that config.cpp writes to
    c_location_ctx& global_location_ctx();
}