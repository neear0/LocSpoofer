#include "launcher.hpp"
#include <windows.h>
#include "handle.hpp"

spoofer::result<spoofer::launched_process_t>
spoofer::launch_and_inject(const std::string& exe_path,
    const std::string& dll_path)
{
    STARTUPINFOA si{};
    PROCESS_INFORMATION pi{};
    si.cb = sizeof(si);

    if (!CreateProcessA(
        nullptr,
        const_cast<char*>(exe_path.c_str()),
        nullptr, nullptr,
        FALSE,
        CREATE_SUSPENDED,   // stay suspended until we inject
        nullptr, nullptr,
        &si, &pi))
    {
        return result<launched_process_t>::failure(
            "CreateProcess failed: " + std::to_string(GetLastError()));
    }

    c_unique_handle process(pi.hProcess);
    c_unique_handle thread(pi.hThread);

    // --- Inject dll_path via LoadLibrary in the remote process ---

    // 1. Allocate memory for the DLL path string in the remote process
    const std::size_t path_size = dll_path.size() + 1;
    void* remote_mem = VirtualAllocEx(process.get(), nullptr, path_size,
        MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remote_mem)
    {
        TerminateProcess(process.get(), 1);
        return result<launched_process_t>::failure(
            "VirtualAllocEx failed: " + std::to_string(GetLastError()));
    }

    // 2. Write the DLL path into the remote process
    if (!WriteProcessMemory(process.get(), remote_mem,
        dll_path.c_str(), path_size, nullptr))
    {
        VirtualFreeEx(process.get(), remote_mem, 0, MEM_RELEASE);
        TerminateProcess(process.get(), 1);
        return result<launched_process_t>::failure(
            "WriteProcessMemory failed: " + std::to_string(GetLastError()));
    }

    // 3. Resolve LoadLibraryA — same address in every process on the same system
    const HMODULE kernel32 = GetModuleHandleA("kernel32.dll");
    if (!kernel32)
    {
        VirtualFreeEx(process.get(), remote_mem, 0, MEM_RELEASE);
        TerminateProcess(process.get(), 1);
        return result<launched_process_t>::failure("GetModuleHandle(kernel32) failed");
    }

    const auto load_library_addr = reinterpret_cast<LPTHREAD_START_ROUTINE>(
        GetProcAddress(kernel32, "LoadLibraryA"));

    if (!load_library_addr)
    {
        VirtualFreeEx(process.get(), remote_mem, 0, MEM_RELEASE);
        TerminateProcess(process.get(), 1);
        return result<launched_process_t>::failure("GetProcAddress(LoadLibraryA) failed");
    }

    // 4. Spawn a remote thread that calls LoadLibraryA(dll_path)
    c_unique_handle remote_thread(
        CreateRemoteThread(process.get(), nullptr, 0,
            load_library_addr, remote_mem, 0, nullptr));

    if (!remote_thread)
    {
        VirtualFreeEx(process.get(), remote_mem, 0, MEM_RELEASE);
        TerminateProcess(process.get(), 1);
        return result<launched_process_t>::failure(
            "CreateRemoteThread failed: " + std::to_string(GetLastError()));
    }

    // 5. Wait for the injection to complete before we let the main thread run
    WaitForSingleObject(remote_thread.get(), INFINITE);
    VirtualFreeEx(process.get(), remote_mem, 0, MEM_RELEASE);

    // 6. Now resume the suspended main thread
    ResumeThread(thread.get());

    const DWORD pid = pi.dwProcessId;

    // Release ownership — caller receives the raw process handle
    HANDLE raw_process = process.get();
    process.reset(); // don't CloseHandle — we're handing it out

    return { launched_process_t{ pid, raw_process } };
}