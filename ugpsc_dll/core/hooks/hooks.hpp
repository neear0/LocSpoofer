#pragma once
#include <windows.h>
#include <hstring.h>
#include <inspectable.h>

namespace hooks
{
    using create_instance_fn = HRESULT(__stdcall*)(REFCLSID, LPUNKNOWN, DWORD, REFIID, LPVOID*);
    using activate_instance_fn = HRESULT(__stdcall*)(HSTRING, IInspectable**);
    using get_activation_factory_fn = HRESULT(__stdcall*)(HSTRING, REFIID, void**);

    void place();
    void remove();

    HRESULT __stdcall hooked_create_instance(REFCLSID rclsid, LPUNKNOWN punk_outer,
        DWORD dw_cls_context, REFIID riid,
        LPVOID* ppv);
    HRESULT __stdcall hooked_activate_instance(HSTRING activatable_class_id,
        IInspectable** instance);
    HRESULT __stdcall hooked_get_activation_factory(HSTRING activatable_class_id,
        REFIID iid, void** factory);
}



