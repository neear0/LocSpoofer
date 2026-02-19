#include "process.hpp"
#include <tlhelp32.h>
#include "handle.hpp"

spoofer::result<DWORD> spoofer::process::find_process_id(std::wstring_view name)
{
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);

    c_unique_handle snapshot(CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0));

    if (!snapshot)
        return result<DWORD>::failure("Failed to create snapshot");

    if (Process32FirstW(snapshot.get(), &entry))
    {
        do
        {
            if (name == entry.szExeFile)
                return { entry.th32ProcessID };
        } while (Process32NextW(snapshot.get(), &entry));
    }

    return result<DWORD>::failure("Process not found");
}

spoofer::result<std::vector<DWORD>>
spoofer::process::find_all_process_ids(std::wstring_view name)
{
    std::vector<DWORD> pids;

    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);

    c_unique_handle snapshot(CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0));

    if (!snapshot)
        return result<std::vector<DWORD>>::failure("Failed to create snapshot");

    if (Process32FirstW(snapshot.get(), &entry))
    {
        do
        {
            if (name == entry.szExeFile)
                pids.push_back(entry.th32ProcessID);
        } while (Process32NextW(snapshot.get(), &entry));
    }

    return { std::move(pids) };
}