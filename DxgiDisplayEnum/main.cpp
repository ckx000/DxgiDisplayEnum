#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <dxgi1_6.h>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#pragma comment(lib, "dxgi.lib")

// ------------------------------------------------------------
// Helpers
// ------------------------------------------------------------

std::wstring WStringFromLuid(const LUID& luid)
{
    std::wstringstream ss;

    ss << L"0x"
        << std::hex
        << std::setw(8)
        << std::setfill(L'0')
        << static_cast<unsigned long>(luid.HighPart)
        << L"-"
        << std::setw(8)
        << std::setfill(L'0')
        << static_cast<unsigned long>(luid.LowPart);

    return ss.str();
}

unsigned long long LuidToUInt64(const LUID& luid)
{
    ULARGE_INTEGER value{};
    value.HighPart = static_cast<DWORD>(luid.HighPart);
    value.LowPart = luid.LowPart;
    return value.QuadPart;
}

std::wstring BoolString(BOOL value)
{
    return value ? L"TRUE" : L"FALSE";
}

std::wstring AdapterFlagsToString(UINT flags)
{
    if (flags == 0)
        return L"NONE";

    std::wstring result;

    if (flags & DXGI_ADAPTER_FLAG_SOFTWARE)
        result += L"SOFTWARE ";

    if (flags & DXGI_ADAPTER_FLAG_REMOTE)
        result += L"REMOTE ";

    return result;
}

std::wstring GetMonitorDeviceName(HMONITOR hMonitor)
{
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);

    if (!GetMonitorInfoW(hMonitor, &info))
        return L"(GetMonitorInfo failed)";

    return info.szDevice;
}

std::wstring GetDisplayDeviceName(const std::wstring& deviceName)
{
    DISPLAY_DEVICEW dd{};
    dd.cb = sizeof(dd);

    if (!EnumDisplayDevicesW(deviceName.c_str(), 0, &dd, 0))
        return L"(EnumDisplayDevices failed)";

    return dd.DeviceString;
}

std::wstring GetDisplayDeviceId(const std::wstring& deviceName)
{
    DISPLAY_DEVICEW dd{};
    dd.cb = sizeof(dd);

    if (!EnumDisplayDevicesW(deviceName.c_str(), 0, &dd, 0))
        return L"(EnumDisplayDevices failed)";

    return dd.DeviceID;
}

std::wstring GetDisplayDeviceKey(const std::wstring& deviceName)
{
    DISPLAY_DEVICEW dd{};
    dd.cb = sizeof(dd);

    if (!EnumDisplayDevicesW(deviceName.c_str(), 0, &dd, 0))
        return L"(EnumDisplayDevices failed)";

    return dd.DeviceKey;
}

// ------------------------------------------------------------
// Main
// ------------------------------------------------------------

int wmain()
{
    std::wcout << L"========================================\n";
    std::wcout << L"DXGI Display / Adapter Mapping Tool\n";
    std::wcout << L"========================================\n\n";

    IDXGIFactory6* factory6 = nullptr;

    HRESULT hr = CreateDXGIFactory1(
        IID_PPV_ARGS(&factory6)
    );

    if (FAILED(hr))
    {
        std::wcerr
            << L"CreateDXGIFactory1 failed. HRESULT = 0x"
            << std::hex
            << static_cast<unsigned long>(hr)
            << L"\n";

        return 1;
    }

    // --------------------------------------------------------
    // Part 1
    // Normal DXGI EnumAdapters1
    // --------------------------------------------------------

    std::wcout
        << L"########################################\n"
        << L"# PART 1: DXGI EnumAdapters1\n"
        << L"########################################\n\n";

    UINT adapterIndex = 0;

    while (true)
    {
        IDXGIAdapter1* adapter = nullptr;

        hr = factory6->EnumAdapters1(
            adapterIndex,
            &adapter
        );

        if (hr == DXGI_ERROR_NOT_FOUND)
            break;

        if (FAILED(hr))
        {
            std::wcout
                << L"EnumAdapters1(" << adapterIndex
                << L") failed: 0x"
                << std::hex
                << static_cast<unsigned long>(hr)
                << std::dec
                << L"\n";

            break;
        }

        DXGI_ADAPTER_DESC1 desc{};

        adapter->GetDesc1(&desc);

        std::wcout
            << L"========================================\n";

        std::wcout
            << L"DXGI Adapter Index : "
            << adapterIndex
            << L"\n";

        std::wcout
            << L"GPU Name           : "
            << desc.Description
            << L"\n";

        std::wcout
            << L"Vendor ID          : 0x"
            << std::hex
            << desc.VendorId
            << L"\n";

        std::wcout
            << L"Device ID          : 0x"
            << desc.DeviceId
            << L"\n";

        std::wcout
            << L"Subsystem ID       : 0x"
            << desc.SubSysId
            << L"\n";

        std::wcout
            << L"Revision           : 0x"
            << desc.Revision
            << L"\n";

        std::wcout
            << L"Adapter LUID       : "
            << WStringFromLuid(desc.AdapterLuid)
            << L"\n";

        std::wcout
            << L"Adapter LUID uint64: "
            << std::dec
            << LuidToUInt64(desc.AdapterLuid)
            << L"\n";

        std::wcout
            << L"Dedicated VRAM     : "
            << (desc.DedicatedVideoMemory / (1024ull * 1024ull))
            << L" MB\n";

        std::wcout
            << L"Dedicated SysMem   : "
            << (desc.DedicatedSystemMemory / (1024ull * 1024ull))
            << L" MB\n";

        std::wcout
            << L"Shared SysMem      : "
            << (desc.SharedSystemMemory / (1024ull * 1024ull))
            << L" MB\n";

        std::wcout
            << L"Flags              : 0x"
            << std::hex
            << desc.Flags
            << std::dec
            << L" ("
            << AdapterFlagsToString(desc.Flags)
            << L")\n";

        // ----------------------------------------------------
        // Enumerate DXGI Outputs
        // ----------------------------------------------------

        std::wcout
            << L"\n  ---- DXGI Outputs ----\n";

        UINT outputIndex = 0;

        while (true)
        {
            IDXGIOutput* output = nullptr;

            hr = adapter->EnumOutputs(
                outputIndex,
                &output
            );

            if (hr == DXGI_ERROR_NOT_FOUND)
                break;

            if (FAILED(hr))
            {
                std::wcout
                    << L"  EnumOutputs("
                    << outputIndex
                    << L") failed: 0x"
                    << std::hex
                    << static_cast<unsigned long>(hr)
                    << std::dec
                    << L"\n";

                break;
            }

            DXGI_OUTPUT_DESC outputDesc{};

            output->GetDesc(&outputDesc);

            std::wcout
                << L"\n  Output "
                << outputIndex
                << L"\n";

            std::wcout
                << L"    DeviceName      : "
                << outputDesc.DeviceName
                << L"\n";

            std::wcout
                << L"    Attached        : "
                << BoolString(outputDesc.AttachedToDesktop)
                << L"\n";

            std::wcout
                << L"    Coordinates     : "
                << outputDesc.DesktopCoordinates.left
                << L", "
                << outputDesc.DesktopCoordinates.top
                << L" -> "
                << outputDesc.DesktopCoordinates.right
                << L", "
                << outputDesc.DesktopCoordinates.bottom
                << L"\n";

            std::wcout
                << L"    Resolution      : "
                << (
                    outputDesc.DesktopCoordinates.right -
                    outputDesc.DesktopCoordinates.left
                    )
                << L" x "
                << (
                    outputDesc.DesktopCoordinates.bottom -
                    outputDesc.DesktopCoordinates.top
                    )
                << L"\n";

            std::wcout
                << L"    Rotation        : "
                << static_cast<int>(outputDesc.Rotation)
                << L"\n";

            std::wcout
                << L"    HMONITOR        : 0x"
                << std::hex
                << reinterpret_cast<uintptr_t>(
                    outputDesc.Monitor
                    )
                << std::dec
                << L"\n";

            if (outputDesc.Monitor)
            {
                std::wstring monitorName =
                    GetMonitorDeviceName(
                        outputDesc.Monitor
                    );

                std::wcout
                    << L"    Monitor Device   : "
                    << monitorName
                    << L"\n";

                std::wcout
                    << L"    Monitor Desc     : "
                    << GetDisplayDeviceName(
                        monitorName
                    )
                    << L"\n";

                std::wcout
                    << L"    Monitor DeviceID : "
                    << GetDisplayDeviceId(
                        monitorName
                    )
                    << L"\n";

                std::wcout
                    << L"    Monitor DeviceKey: "
                    << GetDisplayDeviceKey(
                        monitorName
                    )
                    << L"\n";
            }

            // ------------------------------------------------
            // Try IDXGIOutput6
            // ------------------------------------------------

            IDXGIOutput6* output6 = nullptr;

            hr = output->QueryInterface(
                IID_PPV_ARGS(&output6)
            );

            if (SUCCEEDED(hr))
            {
                DXGI_OUTPUT_DESC1 desc1{};

                hr = output6->GetDesc1(&desc1);

                if (SUCCEEDED(hr))
                {
                    std::wcout
                        << L"    Output6 DeviceName : "
                        << desc1.DeviceName
                        << L"\n";

                    std::wcout
                        << L"    Output6 BitsPerColor: "
                        << desc1.BitsPerColor
                        << L"\n";

                    std::wcout
                        << L"    Output6 ColorSpace : "
                        << static_cast<int>(
                            desc1.ColorSpace
                            )
                        << L"\n";

                    std::wcout
                        << L"    Output6 Min Luminance: "
                        << desc1.MinLuminance
                        << L"\n";

                    std::wcout
                        << L"    Output6 Max Luminance: "
                        << desc1.MaxLuminance
                        << L"\n";

                    std::wcout
                        << L"    Output6 Attached : "
                        << BoolString(
                            desc1.DesktopCoordinates.right !=
                            desc1.DesktopCoordinates.left
                        )
                        << L"\n";
                }

                output6->Release();
            }
            else
            {
                std::wcout
                    << L"    IDXGIOutput6       : NOT AVAILABLE\n";
            }

            output->Release();

            outputIndex++;
        }

        adapter->Release();

        adapterIndex++;
    }

    // --------------------------------------------------------
    // Part 2
    // EnumAdapterByGpuPreference
    //
    // This is especially important because UU explicitly
    // reports support for this API.
    // --------------------------------------------------------

    std::wcout
        << L"\n\n########################################\n"
        << L"# PART 2: EnumAdapterByGpuPreference\n"
        << L"########################################\n\n";

    auto EnumerateGpuPreference =
        [&](DXGI_GPU_PREFERENCE preference,
            const wchar_t* preferenceName)
        {
            std::wcout
                << L"\n========================================\n"
                << L"GPU Preference: "
                << preferenceName
                << L"\n"
                << L"========================================\n";

            UINT index = 0;

            while (true)
            {
                IDXGIAdapter1* adapter = nullptr;

                hr = factory6->EnumAdapterByGpuPreference(
                    index,
                    preference,
                    IID_PPV_ARGS(&adapter)
                );

                if (hr == DXGI_ERROR_NOT_FOUND)
                    break;

                if (FAILED(hr))
                {
                    std::wcout
                        << L"EnumAdapterByGpuPreference("
                        << index
                        << L") failed: 0x"
                        << std::hex
                        << static_cast<unsigned long>(hr)
                        << std::dec
                        << L"\n";

                    break;
                }

                DXGI_ADAPTER_DESC1 desc{};

                adapter->GetDesc1(&desc);

                std::wcout
                    << L"\nAdapter "
                    << index
                    << L"\n";

                std::wcout
                    << L"  GPU Name      : "
                    << desc.Description
                    << L"\n";

                std::wcout
                    << L"  Vendor ID     : 0x"
                    << std::hex
                    << desc.VendorId
                    << L"\n";

                std::wcout
                    << L"  Device ID     : 0x"
                    << desc.DeviceId
                    << L"\n";

                std::wcout
                    << L"  Adapter LUID  : "
                    << WStringFromLuid(desc.AdapterLuid)
                    << L"\n";

                std::wcout
                    << L"  LUID uint64   : "
                    << std::dec
                    << LuidToUInt64(desc.AdapterLuid)
                    << L"\n";

                std::wcout
                    << L"  Flags         : 0x"
                    << std::hex
                    << desc.Flags
                    << std::dec
                    << L"\n";

                adapter->Release();

                index++;
            }
        };

    EnumerateGpuPreference(
        DXGI_GPU_PREFERENCE_MINIMUM_POWER,
        L"MINIMUM_POWER"
    );

    EnumerateGpuPreference(
        DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,
        L"HIGH_PERFORMANCE"
    );

    // --------------------------------------------------------
    // Part 3
    // Win32 Display Enumeration
    //
    // This gives us the Windows-side DISPLAY1 mapping.
    // --------------------------------------------------------

    std::wcout
        << L"\n\n########################################\n"
        << L"# PART 3: Win32 EnumDisplayDevicesW\n"
        << L"########################################\n\n";

    for (DWORD i = 0; i < 32; i++)
    {
        DISPLAY_DEVICEW dd{};
        dd.cb = sizeof(dd);

        if (!EnumDisplayDevicesW(
            nullptr,
            i,
            &dd,
            0))
        {
            break;
        }

        std::wcout
            << L"========================================\n";

        std::wcout
            << L"Display Adapter "
            << i
            << L"\n";

        std::wcout
            << L"  DeviceName     : "
            << dd.DeviceName
            << L"\n";

        std::wcout
            << L"  DeviceString   : "
            << dd.DeviceString
            << L"\n";

        std::wcout
            << L"  DeviceID       : "
            << dd.DeviceID
            << L"\n";

        std::wcout
            << L"  DeviceKey      : "
            << dd.DeviceKey
            << L"\n";

        std::wcout
            << L"  StateFlags     : 0x"
            << std::hex
            << dd.StateFlags
            << std::dec
            << L"\n";

        // Enumerate monitors attached to this display device
        for (DWORD j = 0; j < 16; j++)
        {
            DISPLAY_DEVICEW monitor{};
            monitor.cb = sizeof(monitor);

            if (!EnumDisplayDevicesW(
                dd.DeviceName,
                j,
                &monitor,
                0))
            {
                break;
            }

            std::wcout
                << L"\n    Monitor "
                << j
                << L"\n";

            std::wcout
                << L"      DeviceName   : "
                << monitor.DeviceName
                << L"\n";

            std::wcout
                << L"      DeviceString : "
                << monitor.DeviceString
                << L"\n";

            std::wcout
                << L"      DeviceID     : "
                << monitor.DeviceID
                << L"\n";

            std::wcout
                << L"      DeviceKey    : "
                << monitor.DeviceKey
                << L"\n";

            std::wcout
                << L"      StateFlags   : 0x"
                << std::hex
                << monitor.StateFlags
                << std::dec
                << L"\n";
        }
    }

    // --------------------------------------------------------
    // Part 4
    // HMONITOR -> DISPLAYx mapping
    // --------------------------------------------------------

    std::wcout
        << L"\n\n########################################\n"
        << L"# PART 4: HMONITOR -> DISPLAY mapping\n"
        << L"########################################\n\n";

    struct MonitorData
    {
        HMONITOR handle;
        RECT rect;
        std::wstring deviceName;
    };

    std::vector<MonitorData> monitors;

    EnumDisplayMonitors(
        nullptr,
        nullptr,
        [](HMONITOR hMonitor,
            HDC,
            LPRECT,
            LPARAM lParam) -> BOOL
        {
            auto* list =
                reinterpret_cast<std::vector<MonitorData>*>(
                    lParam
                    );

            MONITORINFOEXW info{};
            info.cbSize = sizeof(info);

            if (GetMonitorInfoW(
                hMonitor,
                &info))
            {
                MonitorData data{};

                data.handle = hMonitor;
                data.rect = info.rcMonitor;
                data.deviceName = info.szDevice;

                list->push_back(data);
            }

            return TRUE;
        },
        reinterpret_cast<LPARAM>(&monitors)
    );

    for (size_t i = 0; i < monitors.size(); i++)
    {
        const auto& m = monitors[i];

        std::wcout
            << L"Monitor "
            << i
            << L"\n";

        std::wcout
            << L"  HMONITOR : 0x"
            << std::hex
            << reinterpret_cast<uintptr_t>(m.handle)
            << std::dec
            << L"\n";

        std::wcout
            << L"  Device   : "
            << m.deviceName
            << L"\n";

        std::wcout
            << L"  Rect     : "
            << m.rect.left
            << L", "
            << m.rect.top
            << L" -> "
            << m.rect.right
            << L", "
            << m.rect.bottom
            << L"\n";

        std::wcout
            << L"  Size     : "
            << (m.rect.right - m.rect.left)
            << L" x "
            << (m.rect.bottom - m.rect.top)
            << L"\n";

        std::wcout
            << L"\n";
    }

    // --------------------------------------------------------
    // End
    // --------------------------------------------------------

    factory6->Release();

    std::wcout
        << L"\n========================================\n"
        << L"Enumeration complete.\n"
        << L"========================================\n";

    std::wcout
        << L"\nPress ENTER to exit...";

    std::wcin.get();

    return 0;
}