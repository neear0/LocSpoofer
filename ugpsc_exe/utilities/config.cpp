#include "config.hpp"
#include <fstream>

std::filesystem::path spoofer::config::config_path()
{
    return "C:\\spoofer\\gps_config.txt";
}

spoofer::result<void> spoofer::config::ensure_directory()
{
    try
    {
        std::filesystem::create_directories(config_path().parent_path());
        return {};
    }
    catch (const std::exception& e)
    {
        return spoofer::result<void>::failure(e.what());
    }
}

spoofer::result<void> spoofer::config::write_location(double lat, double lon,
    double altitude,
    double accuracy)
{
    // Make sure the directory exists before writing
    if (const auto dir = ensure_directory(); !dir.success)
        return dir;

    std::ofstream file(config_path());
    if (!file)
        return spoofer::result<void>::failure("Failed to open config file for writing");

    // Write all four fields so context::c_location_ctx::load_config() can
    // read latitude, longitude, altitude, accuracy without failing mid-stream.
    file << lat << " " << lon << " " << altitude << " " << accuracy << "\n";

    if (!file)
        return spoofer::result<void>::failure("Failed to write config file");

    return {};
}