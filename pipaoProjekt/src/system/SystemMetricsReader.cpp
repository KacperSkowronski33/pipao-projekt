#include "SystemMetricsReader.h"

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <pdh.h>
#include <algorithm>

#pragma comment(lib, "pdh.lib")
#pragma comment(lib, "advapi32.lib")

namespace {
    uint64_t fileTimeToUint64(const FILETIME& ft) {
        ULARGE_INTEGER uli{};
        uli.LowPart = ft.dwLowDateTime;
        uli.HighPart = ft.dwHighDateTime;
        return uli.QuadPart;
    }

    QString readRegistryString(HKEY root, const wchar_t* subKey, const wchar_t* valueName) {
        wchar_t buffer[256]{};
        DWORD bufferSize = sizeof(buffer);
        const LONG status = RegGetValueW(
            root, subKey, valueName,
            RRF_RT_REG_SZ, nullptr, buffer, &bufferSize
        );
        if (status == ERROR_SUCCESS) {
            return QString::fromWCharArray(buffer).trimmed();
        }
        return QStringLiteral("Nieznany");
    }
} 

SystemMetricsReader::SystemMetricsReader() {
    PDH_HQUERY query = nullptr;
    if (PdhOpenQueryW(nullptr, 0, &query) == ERROR_SUCCESS) {
        PDH_HCOUNTER counter = nullptr;
        if (PdhAddEnglishCounterW(query, L"\\PhysicalDisk(_Total)\\% Disk Time", 0, &counter) == ERROR_SUCCESS) {
            PdhCollectQueryData(query); 
            m_pdhQuery = query;
            m_diskCounter = counter;
            m_pdhInitialized = true;
        }
        else {
            PdhCloseQuery(query);
        }
    }
}

SystemMetricsReader::~SystemMetricsReader() {
    if (m_pdhQuery) {
        PdhCloseQuery(static_cast<PDH_HQUERY>(m_pdhQuery));
        m_pdhQuery = nullptr;
    }
}

void SystemMetricsReader::readRamUsage(double& usedMB, double& totalMB) const {
    MEMORYSTATUSEX memStatus{};
    memStatus.dwLength = sizeof(memStatus);

    if (GlobalMemoryStatusEx(&memStatus)) {
        constexpr double bytesToMB = 1024.0 * 1024.0;
        totalMB = static_cast<double>(memStatus.ullTotalPhys) / bytesToMB;
        const double availMB = static_cast<double>(memStatus.ullAvailPhys) / bytesToMB;
        usedMB = totalMB - availMB;
    }
}

double SystemMetricsReader::readCpuUsage() {
    FILETIME idleFt{}, kernelFt{}, userFt{};
    if (!GetSystemTimes(&idleFt, &kernelFt, &userFt)) {
        return 0.0;
    }

    const uint64_t idle = fileTimeToUint64(idleFt);
    const uint64_t kernel = fileTimeToUint64(kernelFt);
    const uint64_t user = fileTimeToUint64(userFt);

    if (!m_cpuInitialized) {
        m_prevIdleTime = idle;
        m_prevKernelTime = kernel;
        m_prevUserTime = user;
        m_cpuInitialized = true;
        return 0.0;
    }

    const uint64_t idleDiff = idle - m_prevIdleTime;
    const uint64_t kernelDiff = kernel - m_prevKernelTime;
    const uint64_t userDiff = user - m_prevUserTime;

    m_prevIdleTime = idle;
    m_prevKernelTime = kernel;
    m_prevUserTime = user;

    const uint64_t totalDiff = kernelDiff + userDiff;
    if (totalDiff == 0) {
        return 0.0;
    }

    const uint64_t busyDiff = (totalDiff > idleDiff) ? (totalDiff - idleDiff) : 0;
    const double usage = (static_cast<double>(busyDiff) * 100.0) / static_cast<double>(totalDiff);
    return std::clamp(usage, 0.0, 100.0);
}

double SystemMetricsReader::readDiskActivity() {
    if (!m_pdhInitialized) {
        return 0.0;
    }

    auto query = static_cast<PDH_HQUERY>(m_pdhQuery);
    auto counter = static_cast<PDH_HCOUNTER>(m_diskCounter);

    if (PdhCollectQueryData(query) != ERROR_SUCCESS) {
        return 0.0;
    }

    PDH_FMT_COUNTERVALUE value{};
    if (PdhGetFormattedCounterValue(counter, PDH_FMT_DOUBLE, nullptr, &value) != ERROR_SUCCESS) {
        return 0.0;
    }

    return std::clamp(value.doubleValue, 0.0, 100.0);
}

SystemInfo SystemMetricsReader::readSystemInfo() const {
    SystemInfo info;

    SYSTEM_INFO sysInfo{};
    GetNativeSystemInfo(&sysInfo);
    info.cpuCores = static_cast<int>(sysInfo.dwNumberOfProcessors);

    double usedMB = 0.0;
    readRamUsage(usedMB, info.totalRamMB);

    info.cpuName = readRegistryString(
        HKEY_LOCAL_MACHINE,
        L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
        L"ProcessorNameString"
    );

    const QString productName = readRegistryString(
        HKEY_LOCAL_MACHINE,
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
        L"ProductName"
    );
    const QString displayVer = readRegistryString(
        HKEY_LOCAL_MACHINE,
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
        L"DisplayVersion"
    );
    const QString build = readRegistryString(
        HKEY_LOCAL_MACHINE,
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
        L"CurrentBuildNumber"
    );

    info.osVersion = QString("%1 %2 (Build %3)").arg(productName, displayVer, build);
    return info;
}
