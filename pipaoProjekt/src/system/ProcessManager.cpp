#include "ProcessManager.h"

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>

#pragma comment(lib, "psapi.lib")

QVector<ProcessInfo> ProcessManager::enumerateProcesses() const {
    QVector<ProcessInfo> result;

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return result;
    }

    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(PROCESSENTRY32W);

    if (Process32FirstW(snapshot, &entry)) {
        do {
            ProcessInfo proc;
            proc.pid = static_cast<uint32_t>(entry.th32ProcessID);
            proc.name = QString::fromWCharArray(entry.szExeFile);
            proc.ramUsageMB = getProcessMemoryMB(proc.pid);
            proc.cpuUsagePercent = 0.0; 
            result.push_back(std::move(proc));
        } while (Process32NextW(snapshot, &entry));
    }

    CloseHandle(snapshot);
    return result;
}

double ProcessManager::getProcessMemoryMB(uint32_t pid) const {
    if (pid == 0) {
        return 0.0;
    }

    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if (!hProcess) {
        return 0.0; 
    }

    PROCESS_MEMORY_COUNTERS pmc{};
    double memMB = 0.0;
    if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc))) {
        constexpr double bytesToMB = 1024.0 * 1024.0;
        memMB = static_cast<double>(pmc.WorkingSetSize) / bytesToMB;
    }

    CloseHandle(hProcess);
    return memMB;
}
