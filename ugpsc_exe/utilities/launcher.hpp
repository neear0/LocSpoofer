#pragma once
#include <string>
#include "result.hpp"

namespace spoofer
{
    struct launched_process_t
    {
        unsigned long pid = 0;
        void* process_handle = nullptr; // kept open so caller can inject
    };

    // Launches exe_path suspended, injects dll_path, then resumes.
    // The process handle inside launched_process_t is left open — caller must
    // close it when done (or wrap it in c_unique_handle).
    result<launched_process_t> launch_and_inject(const std::string& exe_path,
        const std::string& dll_path);
}