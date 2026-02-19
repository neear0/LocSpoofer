#pragma warning(disable: 4995)

#include "../../context.hpp"
#include "hooks.hpp"

#include <locationapi.h>
#include <activation.h>
#include <detours.h>
#include <roapi.h>
#include <winstring.h>
#include <wrl.h>
#include <wrl/implements.h>
#include <wrl/client.h>

#include "../c_spoofed_geolocator.hpp"
#include "../c_spoofed_location.hpp"

using namespace Microsoft::WRL;
using namespace ABI::Windows::Devices::Geolocation;

// ---------------------------------------------------------------------------
// c_fake_geolocator_factory  (hand-rolled COM, avoids WRL template complexity)
// ---------------------------------------------------------------------------
class c_fake_geolocator_factory : public IActivationFactory
{
    LONG ref_count_ = 1;
public:
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override
    {
        if (riid == IID_IUnknown
            || riid == IID_IInspectable
            || riid == IID_IActivationFactory)
        {
            *ppv = static_cast<IActivationFactory*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&ref_count_); }

    STDMETHODIMP_(ULONG) Release() override
    {
        const LONG count = InterlockedDecrement(&ref_count_);
        if (count == 0) delete this;
        return count;
    }

    STDMETHODIMP GetIids(ULONG* iid_count, IID** iids) override
    {
        if (!iid_count || !iids) return E_POINTER;
        *iid_count = 0;
        *iids = nullptr;
        return S_OK;
    }

    STDMETHODIMP GetRuntimeClassName(HSTRING* class_name) override
    {
        static constexpr PCWSTR name = L"Windows.Devices.Geolocation.Geolocator";
        return WindowsCreateString(name, static_cast<UINT32>(wcslen(name)), class_name);
    }

    STDMETHODIMP GetTrustLevel(TrustLevel* trust_level) override
    {
        if (!trust_level) return E_POINTER;
        *trust_level = BaseTrust;
        return S_OK;
    }

    STDMETHODIMP ActivateInstance(IInspectable** instance) override
    {
        if (!instance) return E_POINTER;
        context::global_location_ctx().log_msg(
            "ActivateInstance: returning c_fake_geolocator");

        ComPtr<c_fake_geolocator> fake;
        const HRESULT hr = MakeAndInitialize<c_fake_geolocator>(&fake);
        if (FAILED(hr)) return hr;

        // c_fake_geolocator derives from IGeolocator which derives from
        // IInspectable — cast through IGeolocator* to resolve unambiguously.
        *instance = static_cast<IGeolocator*>(fake.Detach());
        return S_OK;
    }
};

// ---------------------------------------------------------------------------
// Real function pointers
// ---------------------------------------------------------------------------
static hooks::create_instance_fn        real_create_instance = CoCreateInstance;
static hooks::activate_instance_fn      real_activate_instance = nullptr;
static hooks::get_activation_factory_fn real_get_activation_factory = nullptr;

// ---------------------------------------------------------------------------
// Hook implementations
// ---------------------------------------------------------------------------

HRESULT WINAPI hooks::hooked_create_instance(REFCLSID rclsid, LPUNKNOWN punk_outer,
    DWORD dw_cls_context, REFIID riid,
    LPVOID* ppv)
{
    if (rclsid == CLSID_Location && riid == IID_ILocation)
    {
        context::global_location_ctx().log_msg(
            "CoCreateInstance(CLSID_Location) intercepted");
        *ppv = new c_fake_location();
        return S_OK;
    }
    return real_create_instance(rclsid, punk_outer, dw_cls_context, riid, ppv);
}

HRESULT WINAPI hooks::hooked_activate_instance(HSTRING activatable_class_id,
    IInspectable** instance)
{
    UINT32 length = 0;
    const PCWSTR raw = WindowsGetStringRawBuffer(activatable_class_id, &length);

    if (raw && wcsstr(raw, L"Geolocator"))
    {
        context::global_location_ctx().log_msg(
            "RoActivateInstance(Geolocator) intercepted");

        ComPtr<c_fake_geolocator> fake;
        const HRESULT hr = MakeAndInitialize<c_fake_geolocator>(&fake);
        if (FAILED(hr)) return hr;

        // Cast through IGeolocator* to avoid IInspectable diamond ambiguity
        *instance = static_cast<IGeolocator*>(fake.Detach());
        return S_OK;
    }

    return real_activate_instance
        ? real_activate_instance(activatable_class_id, instance)
        : E_NOTIMPL;
}

HRESULT WINAPI hooks::hooked_get_activation_factory(HSTRING activatable_class_id,
    REFIID iid, void** factory)
{
    UINT32 length = 0;
    const PCWSTR raw = WindowsGetStringRawBuffer(activatable_class_id, &length);

    if (raw && wcsstr(raw, L"Geolocator"))
    {
        context::global_location_ctx().log_msg(
            "RoGetActivationFactory(Geolocator) intercepted");
        auto* fact = new c_fake_geolocator_factory();
        const HRESULT hr = fact->QueryInterface(iid, factory);
        fact->Release();
        return hr;
    }

    return real_get_activation_factory
        ? real_get_activation_factory(activatable_class_id, iid, factory)
        : E_NOTIMPL;
}

// ---------------------------------------------------------------------------
// Install / remove
// ---------------------------------------------------------------------------

void hooks::place()
{
    context::global_location_ctx().log_msg("Installing hooks via Detours");

    if (const HMODULE combase = GetModuleHandleA("combase.dll"))
    {
        real_activate_instance = reinterpret_cast<activate_instance_fn>(
            GetProcAddress(combase, "RoActivateInstance"));

        real_get_activation_factory = reinterpret_cast<get_activation_factory_fn>(
            GetProcAddress(combase, "RoGetActivationFactory"));
    }

    DetourTransactionBegin();
    DetourUpdateThread(GetCurrentThread());

    DetourAttach(&reinterpret_cast<PVOID&>(real_create_instance),
        hooked_create_instance);

    if (real_activate_instance)
        DetourAttach(&reinterpret_cast<PVOID&>(real_activate_instance),
            hooked_activate_instance);

    if (real_get_activation_factory)
        DetourAttach(&reinterpret_cast<PVOID&>(real_get_activation_factory),
            hooked_get_activation_factory);

    const LONG error = DetourTransactionCommit();
    if (error == NO_ERROR)
        context::global_location_ctx().log_msg("Hooks installed successfully");
    else
        context::global_location_ctx().log_msg(
            "Hook installation failed: " + std::to_string(error));
}

void hooks::remove()
{
    DetourTransactionBegin();
    DetourUpdateThread(GetCurrentThread());

    DetourDetach(&reinterpret_cast<PVOID&>(real_create_instance),
        hooked_create_instance);

    if (real_activate_instance)
        DetourDetach(&reinterpret_cast<PVOID&>(real_activate_instance),
            hooked_activate_instance);

    if (real_get_activation_factory)
        DetourDetach(&reinterpret_cast<PVOID&>(real_get_activation_factory),
            hooked_get_activation_factory);

    DetourTransactionCommit();
    context::global_location_ctx().log_msg("Hooks removed");
}