#pragma once
#include <windows.h>
#include <vector>
#include <string_view>
#include "result.hpp"

namespace spoofer::process
{
    result<DWORD>              find_process_id(std::wstring_view name);
    result<std::vector<DWORD>> find_all_process_ids(std::wstring_view name);
}