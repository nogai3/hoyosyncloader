#include "BaseUtilites.h"
#include <windows.h>
#include <iostream>
#include <sstream>

std::chrono::steady_clock::time_point BaseUtilites::lastFrame = std::chrono::steady_clock::now();
float BaseUtilites::fps = 0.0f;

float BaseUtilites::GetGenshinGameFPS()
{
    auto now = std::chrono::steady_clock::now();
    std::chrono::duration<float> delta = now - lastFrame;
    lastFrame = now;

    fps = 1.0f / delta.count();
    return fps;
}

char* BaseUtilites::GetGenshinGameVersion()
{
    static char version[128] = { 0 };
    DWORD handle = 0;
    DWORD size = GetFileVersionInfoSizeA("GenshinImpact.exe", &handle);
    if (size > 0)
    {
        std::vector<char> data(size);
        if (GetFileVersionInfoA("GenshinImpact.exe", 0, size, data.data()))
        {
            VS_FIXEDFILEINFO* fileInfo = nullptr;
            UINT len = 0;
            if (VerQueryValueA(data.data(), "\\", (LPVOID*)&fileInfo, &len))
            {
                snprintf(version, sizeof(version), "%d.%d.%d.%d",
                    HIWORD(fileInfo->dwFileVersionMS),
                    LOWORD(fileInfo->dwFileVersionMS),
                    HIWORD(fileInfo->dwFileVersionLS),
                    LOWORD(fileInfo->dwFileVersionLS));
            }
        }
    }
    return version;
}

char* BaseUtilites::GetSystemProccessor()
{
    static char cpu[128] = { 0 };
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
        "HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
        0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        DWORD bufSize = sizeof(cpu);
        RegQueryValueExA(hKey, "ProcessorNameString", nullptr, nullptr, (LPBYTE)cpu, &bufSize);
        RegCloseKey(hKey);
    }
    return cpu;
}

char* BaseUtilites::GetSystemVideoCard()
{
    static char gpu[128] = { 0 };
    DISPLAY_DEVICEA dd;
    dd.cb = sizeof(dd);
    if (EnumDisplayDevicesA(nullptr, 0, &dd, 0))
    {
        strncpy_s(gpu, dd.DeviceString, sizeof(gpu) - 1);
    }
    return gpu;
}

char* BaseUtilites::GetSystemRAM()
{
    static char ram[64] = { 0 };
    MEMORYSTATUSEX statex;
    statex.dwLength = sizeof(statex);
    GlobalMemoryStatusEx(&statex);
    size_t totalGB = statex.ullTotalPhys / (1024 * 1024 * 1024);
    snprintf(ram, sizeof(ram), "%zu GB", totalGB);
    return ram;
}
