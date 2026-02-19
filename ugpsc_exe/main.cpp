#include <unordered_map>
#include <functional>
#include <string>
#include "utilities/config.hpp"
#include <unordered_map>
#include <functional>
#include <string>

#include "utilities/launcher.hpp"


static constexpr const char* k_dll_path = "C:\\spoofer\\spoofer.dll";
static constexpr const char* k_target = "C:\\Program Files\\BraveSoftware\\Brave-Browser\\Application\\brave.exe"; // replace as needed

int main(int argc, char* argv[])
{
    using command_fn = std::function<int()>;

    std::unordered_map<std::string, command_fn> commands;

    commands["paris"] = [] {
        const auto r = spoofer::config::write_location(48.8566, 2.3522);
        if (!r.success) return 1;
        const auto launch = spoofer::launch_and_inject(k_target, k_dll_path);
        return launch.success ? 0 : 1;
        };

    commands["tokyo"] = [] {
        const auto r = spoofer::config::write_location(35.6762, 139.6503);
        if (!r.success) return 1;
        const auto launch = spoofer::launch_and_inject(k_target, k_dll_path);
        return launch.success ? 0 : 1;
        };

    if (argc < 2)
        return 1;

    const std::string cmd = argv[1];

    if (const auto it = commands.find(cmd); it != commands.end())
        return it->second();

    return 1;
}