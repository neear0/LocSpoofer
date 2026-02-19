#pragma once
#include <filesystem>
#include "result.hpp"

namespace spoofer::config
{
    std::filesystem::path config_path();
    result<void> ensure_directory();
    // Writes all four fields so the DLL can read them back correctly
    result<void> write_location(double lat, double lon,
        double altitude = 100.0,
        double accuracy = 10.0);
}