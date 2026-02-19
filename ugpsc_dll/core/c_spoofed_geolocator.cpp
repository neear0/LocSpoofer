#include "c_spoofed_geolocator.hpp"
#include "../context.hpp"

// ============================================================
// c_fake_geocoordinate
// ============================================================

STDMETHODIMP c_fake_geocoordinate::get_Latitude(DOUBLE* value)
{
    if (!value) return E_POINTER;
    *value = context::global_location_ctx().get_current_location().latitude;
    return S_OK;
}

STDMETHODIMP c_fake_geocoordinate::get_Longitude(DOUBLE* value)
{
    if (!value) return E_POINTER;
    *value = context::global_location_ctx().get_current_location().longitude;
    return S_OK;
}

STDMETHODIMP c_fake_geocoordinate::get_Altitude(__FIReference_1_double** value)
{
    if (!value) return E_POINTER;
    *value = nullptr;
    return S_OK;
}

STDMETHODIMP c_fake_geocoordinate::get_Accuracy(DOUBLE* value)
{
    if (!value) return E_POINTER;
    *value = context::global_location_ctx().get_current_location().accuracy;
    return S_OK;
}

STDMETHODIMP c_fake_geocoordinate::get_AltitudeAccuracy(__FIReference_1_double** value)
{
    if (!value) return E_POINTER;
    *value = nullptr;
    return S_OK;
}

STDMETHODIMP c_fake_geocoordinate::get_Heading(__FIReference_1_double** value)
{
    if (!value) return E_POINTER;
    *value = nullptr;
    return S_OK;
}

STDMETHODIMP c_fake_geocoordinate::get_Speed(__FIReference_1_double** value)
{
    if (!value) return E_POINTER;
    *value = nullptr;
    return S_OK;
}

STDMETHODIMP c_fake_geocoordinate::get_Timestamp(DateTime* value)
{
    if (!value) return E_POINTER;
    FILETIME ft{};
    GetSystemTimeAsFileTime(&ft);
    value->UniversalTime = (static_cast<INT64>(ft.dwHighDateTime) << 32)
        | ft.dwLowDateTime;
    return S_OK;
}

// ============================================================
// c_fake_geoposition
// ============================================================

STDMETHODIMP c_fake_geoposition::get_Coordinate(IGeocoordinate** value)
{
    if (!value) return E_POINTER;
    context::global_location_ctx().log_msg("get_Coordinate: returning fake coordinate");
    return MakeAndInitialize<c_fake_geocoordinate>(value);
}

STDMETHODIMP c_fake_geoposition::get_CivicAddress(ICivicAddress** value)
{
    if (!value) return E_POINTER;
    *value = nullptr;
    return S_OK;
}

// ============================================================
// c_fake_geopos_async_op
// ============================================================

STDMETHODIMP c_fake_geopos_async_op::put_Completed(
    IAsyncOperationCompletedHandler<Geoposition*>* handler)
{
    completed_handler_ = handler;
    if (handler)
        handler->Invoke(this, AsyncStatus::Completed);
    return S_OK;
}

STDMETHODIMP c_fake_geopos_async_op::get_Completed(
    IAsyncOperationCompletedHandler<Geoposition*>** handler)
{
    if (!handler) return E_POINTER;
    return completed_handler_.CopyTo(handler);
}

STDMETHODIMP c_fake_geopos_async_op::GetResults(IGeoposition** results)
{
    if (!results) return E_POINTER;
    context::global_location_ctx().log_msg("GetResults: returning fake geoposition");
    return MakeAndInitialize<c_fake_geoposition>(results);
}

STDMETHODIMP c_fake_geopos_async_op::get_Id(UINT32* id)
{
    if (!id) return E_POINTER;
    *id = 1;
    return S_OK;
}

STDMETHODIMP c_fake_geopos_async_op::get_Status(AsyncStatus* status)
{
    if (!status) return E_POINTER;
    *status = AsyncStatus::Completed;
    return S_OK;
}

STDMETHODIMP c_fake_geopos_async_op::get_ErrorCode(HRESULT* error_code)
{
    if (!error_code) return E_POINTER;
    *error_code = S_OK;
    return S_OK;
}

STDMETHODIMP c_fake_geopos_async_op::Cancel() { return S_OK; }
STDMETHODIMP c_fake_geopos_async_op::Close() { return S_OK; }

// ============================================================
// c_fake_geolocator
// ============================================================

STDMETHODIMP c_fake_geolocator::GetGeopositionAsync(
    __FIAsyncOperation_1_Windows__CDevices__CGeolocation__CGeoposition** value)
{
    if (!value) return E_POINTER;
    context::global_location_ctx().log_msg("GetGeopositionAsync: returning fake async op");
    return MakeAndInitialize<c_fake_geopos_async_op>(value);
}

STDMETHODIMP c_fake_geolocator::GetGeopositionAsyncWithAgeAndTimeout(
    TimeSpan /*maximum_age*/,
    TimeSpan /*timeout*/,
    __FIAsyncOperation_1_Windows__CDevices__CGeolocation__CGeoposition** value)
{
    if (!value) return E_POINTER;
    context::global_location_ctx().log_msg("GetGeopositionAsyncWithAgeAndTimeout: returning fake async op");
    return MakeAndInitialize<c_fake_geopos_async_op>(value);
}

STDMETHODIMP c_fake_geolocator::add_PositionChanged(
    __FITypedEventHandler_2_Windows__CDevices__CGeolocation__CGeolocator_Windows__CDevices__CGeolocation__CPositionChangedEventArgs* /*handler*/,
    EventRegistrationToken* token)
{
    if (token) token->value = 1;
    return S_OK;
}

STDMETHODIMP c_fake_geolocator::remove_PositionChanged(EventRegistrationToken /*token*/)
{
    return S_OK;
}

STDMETHODIMP c_fake_geolocator::add_StatusChanged(
    __FITypedEventHandler_2_Windows__CDevices__CGeolocation__CGeolocator_Windows__CDevices__CGeolocation__CStatusChangedEventArgs* /*handler*/,
    EventRegistrationToken* token)
{
    if (token) token->value = 1;
    return S_OK;
}

STDMETHODIMP c_fake_geolocator::remove_StatusChanged(EventRegistrationToken /*token*/)
{
    return S_OK;
}

STDMETHODIMP c_fake_geolocator::get_DesiredAccuracy(PositionAccuracy* value)
{
    if (!value) return E_POINTER;
    *value = PositionAccuracy_High;
    return S_OK;
}

STDMETHODIMP c_fake_geolocator::put_DesiredAccuracy(PositionAccuracy /*value*/)
{
    return S_OK;
}

STDMETHODIMP c_fake_geolocator::get_MovementThreshold(DOUBLE* value)
{
    if (!value) return E_POINTER;
    *value = 0.0;
    return S_OK;
}

STDMETHODIMP c_fake_geolocator::put_MovementThreshold(DOUBLE /*value*/)
{
    return S_OK;
}

STDMETHODIMP c_fake_geolocator::get_ReportInterval(UINT32* value)
{
    if (!value) return E_POINTER;
    *value = 1000;
    return S_OK;
}

STDMETHODIMP c_fake_geolocator::put_ReportInterval(UINT32 /*value*/)
{
    return S_OK;
}

STDMETHODIMP c_fake_geolocator::get_LocationStatus(PositionStatus* value)
{
    if (!value) return E_POINTER;
    *value = PositionStatus_Ready;
    return S_OK;
}

// IGeolocator2 stubs — not wired into a base interface on this class;
// present so nothing breaks if called directly through our fake pointer.
STDMETHODIMP c_fake_geolocator::get_DesiredAccuracyInMeters(__FIReference_1_UINT32** value)
{
    if (!value) return E_POINTER;
    *value = nullptr;
    return S_OK;
}

STDMETHODIMP c_fake_geolocator::put_DesiredAccuracyInMeters(__FIReference_1_UINT32* /*value*/)
{
    return S_OK;
}