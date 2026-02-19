#pragma warning(disable: 4995)

#include "c_spoofed_location.hpp"
#include "../context.hpp"
#include <sensors.h>

// ============================================================
// c_fake_location_report
// ============================================================

c_fake_location_report::c_fake_location_report()
    : ref_count_(1)
{
}

STDMETHODIMP c_fake_location_report::QueryInterface(REFIID reference_id, void** ppv)
{
    if (reference_id == IID_IUnknown
        || reference_id == IID_ILocationReport
        || reference_id == IID_ILatLongReport)
    {
        *ppv = static_cast<ILatLongReport*>(this);
        AddRef();
        return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
}

STDMETHODIMP_(ULONG) c_fake_location_report::AddRef()
{
    return InterlockedIncrement(&ref_count_);
}

STDMETHODIMP_(ULONG) c_fake_location_report::Release()
{
    const LONG count = InterlockedDecrement(&ref_count_);
    if (count == 0)
        delete this;
    return count;
}

STDMETHODIMP c_fake_location_report::GetSensorID(SENSOR_ID* /*sensor_id*/)
{
    return S_OK;
}

STDMETHODIMP c_fake_location_report::GetTimestamp(SYSTEMTIME* creation_time)
{
    GetSystemTime(creation_time);
    return S_OK;
}

STDMETHODIMP c_fake_location_report::GetValue(REFPROPERTYKEY key, PROPVARIANT* value)
{
    PropVariantInit(value);

    const context::location_t loc = context::global_location_ctx().get_current_location();

    if (key == SENSOR_DATA_TYPE_LATITUDE_DEGREES)
    {
        value->vt = VT_R8;
        value->dblVal = loc.latitude;
        context::global_location_ctx().log_msg(
            "GetValue: latitude " + std::to_string(loc.latitude));
        return S_OK;
    }
    if (key == SENSOR_DATA_TYPE_LONGITUDE_DEGREES)
    {
        value->vt = VT_R8;
        value->dblVal = loc.longitude;
        context::global_location_ctx().log_msg(
            "GetValue: longitude " + std::to_string(loc.longitude));
        return S_OK;
    }
    if (key == SENSOR_DATA_TYPE_ALTITUDE_ELLIPSOID_METERS)
    {
        value->vt = VT_R8;
        value->dblVal = loc.altitude;
        return S_OK;
    }
    if (key == SENSOR_DATA_TYPE_ERROR_RADIUS_METERS)
    {
        value->vt = VT_R8;
        value->dblVal = loc.accuracy;
        return S_OK;
    }

    return E_INVALIDARG;
}

STDMETHODIMP c_fake_location_report::GetLatitude(DOUBLE* latitude)
{
    if (!latitude) return E_POINTER;
    const context::location_t loc = context::global_location_ctx().get_current_location();
    *latitude = loc.latitude;
    context::global_location_ctx().log_msg(
        "GetLatitude: " + std::to_string(loc.latitude));
    return S_OK;
}

STDMETHODIMP c_fake_location_report::GetLongitude(DOUBLE* longitude)
{
    if (!longitude) return E_POINTER;
    const context::location_t loc = context::global_location_ctx().get_current_location();
    *longitude = loc.longitude;
    context::global_location_ctx().log_msg(
        "GetLongitude: " + std::to_string(loc.longitude));
    return S_OK;
}

STDMETHODIMP c_fake_location_report::GetErrorRadius(DOUBLE* error_radius)
{
    if (!error_radius) return E_POINTER;
    *error_radius = context::global_location_ctx().get_current_location().accuracy;
    return S_OK;
}

STDMETHODIMP c_fake_location_report::GetAltitude(DOUBLE* altitude)
{
    if (!altitude) return E_POINTER;
    *altitude = context::global_location_ctx().get_current_location().altitude;
    return S_OK;
}

STDMETHODIMP c_fake_location_report::GetAltitudeError(DOUBLE* altitude_error)
{
    if (!altitude_error) return E_POINTER;
    *altitude_error = 10.0;
    return S_OK;
}

// ============================================================
// c_fake_location
// ============================================================

c_fake_location::c_fake_location()
    : ref_count_(1)
{
}

STDMETHODIMP c_fake_location::QueryInterface(REFIID reference_id, void** ppv)
{
    if (reference_id == IID_IUnknown || reference_id == IID_ILocation)
    {
        *ppv = static_cast<ILocation*>(this);
        AddRef();
        return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
}

STDMETHODIMP_(ULONG) c_fake_location::AddRef()
{
    return InterlockedIncrement(&ref_count_);
}

STDMETHODIMP_(ULONG) c_fake_location::Release()
{
    const LONG count = InterlockedDecrement(&ref_count_);
    if (count == 0)
        delete this;
    return count;
}

STDMETHODIMP c_fake_location::RegisterForReport(ILocationEvents* /*events*/,
    REFIID /*report_type*/,
    DWORD /*requested_report_interval*/)
{
    context::global_location_ctx().log_msg("RegisterForReport called");
    return S_OK;
}

STDMETHODIMP c_fake_location::UnregisterForReport(REFIID /*report_type*/)
{
    return S_OK;
}

STDMETHODIMP c_fake_location::GetReport(REFIID report_type,
    ILocationReport** location_report)
{
    if (!location_report) return E_POINTER;
    context::global_location_ctx().log_msg("GetReport: returning fake location");

    if (report_type == IID_ILatLongReport)
    {
        *location_report = new c_fake_location_report();
        return S_OK;
    }

    return E_INVALIDARG;
}

STDMETHODIMP c_fake_location::GetReportStatus(REFIID /*report_type*/,
    LOCATION_REPORT_STATUS* status)
{
    if (!status) return E_POINTER;
    *status = REPORT_RUNNING;
    return S_OK;
}

STDMETHODIMP c_fake_location::GetReportInterval(REFIID /*report_type*/,
    DWORD* milliseconds)
{
    if (!milliseconds) return E_POINTER;
    *milliseconds = 1000;
    return S_OK;
}

STDMETHODIMP c_fake_location::SetReportInterval(REFIID /*report_type*/,
    DWORD /*milliseconds*/)
{
    return S_OK;
}

STDMETHODIMP c_fake_location::GetDesiredAccuracy(
    REFIID /*report_type*/,
    LOCATION_DESIRED_ACCURACY* desired_accuracy)
{
    if (!desired_accuracy) return E_POINTER;
    *desired_accuracy = LOCATION_DESIRED_ACCURACY_HIGH;
    return S_OK;
}

STDMETHODIMP c_fake_location::SetDesiredAccuracy(
    REFIID /*report_type*/,
    LOCATION_DESIRED_ACCURACY /*desired_accuracy*/)
{
    return S_OK;
}

STDMETHODIMP c_fake_location::RequestPermissions(HWND /*parent*/,
    IID* /*report_types*/,
    ULONG /*count*/,
    BOOL /*modal*/)
{
    return S_OK;
}