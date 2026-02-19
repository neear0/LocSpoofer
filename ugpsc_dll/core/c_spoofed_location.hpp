#pragma once

#pragma warning(disable: 4995) // ILocation APIs deprecated since Win8 — we know

#include <windows.h>
#include <locationapi.h>

class c_fake_location_report : public ILatLongReport
{
    LONG ref_count_;
public:
    c_fake_location_report();

    STDMETHOD(QueryInterface)(REFIID reference_id, void** ppv);
    STDMETHOD_(ULONG, AddRef)();
    STDMETHOD_(ULONG, Release)();

    STDMETHOD(GetSensorID)(SENSOR_ID* sensor_id);
    STDMETHOD(GetTimestamp)(SYSTEMTIME* creation_time);
    STDMETHOD(GetValue)(REFPROPERTYKEY key, PROPVARIANT* value);
    STDMETHOD(GetLatitude)(DOUBLE* latitude);
    STDMETHOD(GetLongitude)(DOUBLE* longitude);
    STDMETHOD(GetErrorRadius)(DOUBLE* error_radius);
    STDMETHOD(GetAltitude)(DOUBLE* altitude);
    STDMETHOD(GetAltitudeError)(DOUBLE* altitude_error);
};

class c_fake_location : public ILocation
{
    LONG ref_count_;
public:
    c_fake_location();

    STDMETHOD(QueryInterface)(REFIID reference_id, void** ppv);
    STDMETHOD_(ULONG, AddRef)();
    STDMETHOD_(ULONG, Release)();

    STDMETHOD(RegisterForReport)(ILocationEvents* events, REFIID report_type,
        DWORD requested_report_interval);
    STDMETHOD(UnregisterForReport)(REFIID report_type);
    STDMETHOD(GetReport)(REFIID report_type, ILocationReport** location_report);
    STDMETHOD(GetReportStatus)(REFIID report_type, LOCATION_REPORT_STATUS* status);
    STDMETHOD(GetReportInterval)(REFIID report_type, DWORD* milliseconds);
    STDMETHOD(SetReportInterval)(REFIID report_type, DWORD milliseconds);
    STDMETHOD(GetDesiredAccuracy)(REFIID report_type,
        LOCATION_DESIRED_ACCURACY* desired_accuracy);
    STDMETHOD(SetDesiredAccuracy)(REFIID report_type,
        LOCATION_DESIRED_ACCURACY desired_accuracy);
    STDMETHOD(RequestPermissions)(HWND parent, IID* report_types, ULONG count,
        BOOL modal);
};