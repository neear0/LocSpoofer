#include "context.hpp"
#include <fstream>

context::c_location_ctx::c_location_ctx(const std::string& config_path,
    const std::string& log_path)
    : config_path_(config_path)
    , log_path_(log_path)
{
    load_config();
}

context::location_t context::c_location_ctx::get_current_location() const
{
    std::lock_guard lock(location_mutex_);
    return location_;
}

void context::c_location_ctx::load_config()
{
    std::ifstream config(config_path_);
    if (!config)
    {
        log_msg("Failed to open config file: " + config_path_);
        return;
    }

    location_t temp;

    // Must read all four fields — write_location() always writes all four
    config >> temp.latitude >> temp.longitude
        >> temp.altitude >> temp.accuracy;

    if (!config)
    {
        log_msg("Invalid config format (expected: lat lon altitude accuracy) in: " + config_path_);
        return;
    }

    {
        std::lock_guard lock(location_mutex_);
        location_ = temp;
    }

    log_msg("Config loaded: lat=" + std::to_string(temp.latitude)
        + " lon=" + std::to_string(temp.longitude)
        + " alt=" + std::to_string(temp.altitude)
        + " acc=" + std::to_string(temp.accuracy));
}

void context::c_location_ctx::log_msg(const std::string& msg) const
{
    std::lock_guard lock(log_mutex_);
    if (std::ofstream log(log_path_, std::ios::app); log)
        log << msg << '\n';
}

context::c_location_ctx& context::global_location_ctx()
{
    // Use the SAME path that spoofer::config::config_path() returns
    static c_location_ctx instance("C:\\spoofer\\gps_config.txt",
        "C:\\spoofer\\spoofer.log");
    return instance;
}