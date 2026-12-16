#pragma once

#include <QDateTime>
#include <QMetaType>
#include <QString>
#include <QVector>
#include <cstdint>

struct SystemSnapshot {
    QDateTime timestamp;
    double cpuUsagePercent = 0.0;
    double ramUsedMB = 0.0;
    double ramTotalMB = 0.0;
    double diskActivityPercent = 0.0;
    int processCount = 0;
};

struct ProcessInfo {
    uint32_t pid = 0;
    QString name;
    double ramUsageMB = 0.0;
    double cpuUsagePercent = 0.0;
};

struct SystemInfo {
    QString osVersion;
    QString cpuName;
    int cpuCores = 0;
    double totalRamMB = 0.0;
};

struct AlertConfig {
    double cpuThresholdPercent = 85.0;
    double ramThresholdPercent = 85.0;
    double diskThresholdPercent = 90.0;
    bool enabled = false;
};

Q_DECLARE_METATYPE(SystemSnapshot)
Q_DECLARE_METATYPE(ProcessInfo)
Q_DECLARE_METATYPE(QVector<ProcessInfo>)
