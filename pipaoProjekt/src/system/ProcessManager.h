#pragma once

#include <QVector>
#include <cstdint>
#include "src/domain/Types.h"

class ProcessManager {
private:
    double getProcessMemoryMB(uint32_t pid) const;
public:
    ProcessManager() = default;
    QVector<ProcessInfo> enumerateProcesses() const;
};
