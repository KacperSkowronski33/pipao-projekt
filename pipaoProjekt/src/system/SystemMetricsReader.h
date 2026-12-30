#pragma once

#include <cstdint>
#include "Types.h"

class SystemMetricsReader {
private:
    uint64_t m_prevIdleTime = 0;
    uint64_t m_prevKernelTime = 0;
    uint64_t m_prevUserTime = 0;
    bool m_cpuInitialized = false;

    void* m_pdhQuery = nullptr;
    void* m_diskCounter = nullptr;
    bool m_pdhInitialized = false;
public:
    SystemMetricsReader();
    ~SystemMetricsReader();

    SystemMetricsReader(const SystemMetricsReader&) = delete;
    SystemMetricsReader& operator=(const SystemMetricsReader&) = delete;

    void readRamUsage(double& usedMB, double& totalMB) const;
    double readCpuUsage();
    double readDiskActivity();
    SystemInfo readSystemInfo() const;

};
