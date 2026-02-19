#pragma once

#pragma warning(disable: 4995)

#include <windows.h>
#include <windows.devices.geolocation.h>
#include <wrl.h>
#include <wrl/implements.h>
#include <wrl/client.h>

using namespace Microsoft::WRL;
using namespace ABI::Windows::Devices::Geolocation;
using namespace ABI::Windows::Foundation;

// ---------------------------------------------------------------------------
// c_fake_geocoordinate  (IGeocoordinate only — get_Point is on IGeocoordinate2)
// ---------------------------------------------------------------------------
class c_fake_geocoordinate
    : public RuntimeClass<RuntimeClassFlags<WinRtClassicComMix>,
    IGeocoordinate>
{
    InspectableClass(L"c_fake_geocoordinate", BaseTrust);
public:
    STDMETHOD(get_Latitude)(DOUBLE* value) override;
    STDMETHOD(get_Longitude)(DOUBLE* value) override;
    STDMETHOD(get_Altitude)(__FIReference_1_double** value) override;
    STDMETHOD(get_Accuracy)(DOUBLE* value) override;
    STDMETHOD(get_AltitudeAccuracy)(__FIReference_1_double** value) override;
    STDMETHOD(get_Heading)(__FIReference_1_double** value) override;
    STDMETHOD(get_Speed)(__FIReference_1_double** value) override;
    STDMETHOD(get_Timestamp)(DateTime* value) override;
};

// ---------------------------------------------------------------------------
// c_fake_geoposition
// ---------------------------------------------------------------------------
class c_fake_geoposition
    : public RuntimeClass<RuntimeClassFlags<WinRtClassicComMix>,
    IGeoposition>
{
    InspectableClass(L"c_fake_geoposition", BaseTrust);
public:
    STDMETHOD(get_Coordinate)(IGeocoordinate** value) override;
    STDMETHOD(get_CivicAddress)(ICivicAddress** value) override;
};

// ---------------------------------------------------------------------------
// c_fake_geopos_async_op
//   IAsyncInfo must be listed explicitly — it's a separate vtable in the ABI.
// ---------------------------------------------------------------------------
class c_fake_geopos_async_op
    : public RuntimeClass<
    RuntimeClassFlags<WinRtClassicComMix>,
    IAsyncOperation<Geoposition*>,
    IAsyncInfo>
{
    InspectableClass(L"c_fake_geopos_async_op", BaseTrust);
public:
    STDMETHOD(put_Completed)(
        IAsyncOperationCompletedHandler<Geoposition*>* handler) override;
    STDMETHOD(get_Completed)(
        IAsyncOperationCompletedHandler<Geoposition*>** handler) override;
    STDMETHOD(GetResults)(IGeoposition** results) override;

    // IAsyncInfo
    STDMETHOD(get_Id)(UINT32* id) override;
    STDMETHOD(get_Status)(AsyncStatus* status) override;
    STDMETHOD(get_ErrorCode)(HRESULT* error_code) override;
    STDMETHOD(Cancel)() override;
    STDMETHOD(Close)() override;

private:
    ComPtr<IAsyncOperationCompletedHandler<Geoposition*>> completed_handler_;
};

// ---------------------------------------------------------------------------
// c_fake_geolocator
//   IGeolocator2 is NOT listed as a base — its presence causes a diamond
//   IInspectable ambiguity when assigning to IInspectable* in the factory.
//   get_DesiredAccuracyInMeters / put_DesiredAccuracyInMeters are still
//   implemented as non-override stubs; callers that QI for IGeolocator2
//   will get E_NOINTERFACE, which is acceptable.
// ---------------------------------------------------------------------------
class c_fake_geolocator
    : public RuntimeClass<RuntimeClassFlags<WinRtClassicComMix>,
    IGeolocator>
{
    InspectableClass(L"Windows.Devices.Geolocation.Geolocator", BaseTrust);
public:
    STDMETHOD(GetGeopositionAsync)(
        __FIAsyncOperation_1_Windows__CDevices__CGeolocation__CGeoposition** value) override;

    STDMETHOD(GetGeopositionAsyncWithAgeAndTimeout)(
        TimeSpan maximum_age,
        TimeSpan timeout,
        __FIAsyncOperation_1_Windows__CDevices__CGeolocation__CGeoposition** value) override;

    STDMETHOD(add_PositionChanged)(
        __FITypedEventHandler_2_Windows__CDevices__CGeolocation__CGeolocator_Windows__CDevices__CGeolocation__CPositionChangedEventArgs* handler,
        EventRegistrationToken* token) override;
    STDMETHOD(remove_PositionChanged)(EventRegistrationToken token) override;

    STDMETHOD(add_StatusChanged)(
        __FITypedEventHandler_2_Windows__CDevices__CGeolocation__CGeolocator_Windows__CDevices__CGeolocation__CStatusChangedEventArgs* handler,
        EventRegistrationToken* token) override;
    STDMETHOD(remove_StatusChanged)(EventRegistrationToken token) override;

    STDMETHOD(get_DesiredAccuracy)(PositionAccuracy* value) override;
    STDMETHOD(put_DesiredAccuracy)(PositionAccuracy value) override;
    STDMETHOD(get_MovementThreshold)(DOUBLE* value) override;
    STDMETHOD(put_MovementThreshold)(DOUBLE value) override;
    STDMETHOD(get_ReportInterval)(UINT32* value) override;
    STDMETHOD(put_ReportInterval)(UINT32 value) override;
    STDMETHOD(get_LocationStatus)(PositionStatus* value) override;

    // IGeolocator2 stubs — no override, no base class, still callable via vtable
    // if the app happens to QI for IGeolocator2 and we add it later
    STDMETHOD(get_DesiredAccuracyInMeters)(__FIReference_1_UINT32** value);
    STDMETHOD(put_DesiredAccuracyInMeters)(__FIReference_1_UINT32* value);
};