#include "TelemetryWorker.h"
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

TelemetryWorker::TelemetryWorker(QObject* parent)
    : QObject(parent) {}

void TelemetryWorker::start(int intervalMs) {
    if (!m_timer) {
        m_timer = new QTimer(this);
        connect(m_timer, &QTimer::timeout, this, &TelemetryWorker::collectMetrics);
    }
    m_timer->start(intervalMs);
    collectMetrics(); 
}

void TelemetryWorker::stop() {
    if (m_timer && m_timer->isActive()) {
        m_timer->stop();
    }
}

void TelemetryWorker::collectMetrics() {
    SystemSnapshot snapshot;
    snapshot.timestamp = QDateTime::currentDateTime();

    readRamUsage(snapshot.ramUsedMB, snapshot.ramTotalMB);
    snapshot.cpuUsagePercent = readCpuUsage();
    snapshot.diskActivityPercent = readDiskActivity();

    QVector<ProcessInfo> processes; 
    snapshot.processCount = processes.size();

    emit sampleCollected(snapshot, processes);
}

void TelemetryWorker::readRamUsage(double& usedMB, double& totalMB) const {
    MEMORYSTATUSEX memStatus{};
    memStatus.dwLength = sizeof(memStatus);

    if (GlobalMemoryStatusEx(&memStatus)) {
        constexpr double bytesToMB = 1024.0 * 1024.0;
        totalMB = static_cast<double>(memStatus.ullTotalPhys) / bytesToMB;
        const double availMB = static_cast<double>(memStatus.ullAvailPhys) / bytesToMB;
        usedMB = totalMB - availMB;
    }
}

double TelemetryWorker::readCpuUsage() { return 0.0; }
double TelemetryWorker::readDiskActivity() { return 0.0; }
