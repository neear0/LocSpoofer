#include "core/hooks/hooks.hpp"
#include "context.hpp"
#include <windows.h>

int __stdcall DllMain(const HMODULE h_module, const DWORD ul_reason_for_call, LPVOID /*lp_reserved*/)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(h_module);
        context::global_location_ctx().log_msg("DLL injected — initializing hooks");
        context::global_location_ctx().load_config();
        hooks::place();
        break;

    case DLL_PROCESS_DETACH:
        context::global_location_ctx().log_msg("DLL detaching — removing hooks");
        hooks::remove();
        break;
default: ;
    }

    return TRUE;
}