#include "TelemetryWorker.h"

TelemetryWorker::TelemetryWorker(QObject* parent)
    : QObject(parent) {}

SystemInfo TelemetryWorker::fetchSystemInfo() const {
    return m_metricsReader.readSystemInfo();
}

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

    m_metricsReader.readRamUsage(snapshot.ramUsedMB, snapshot.ramTotalMB);
    snapshot.cpuUsagePercent = m_metricsReader.readCpuUsage();
    snapshot.diskActivityPercent = m_metricsReader.readDiskActivity();

    QVector<ProcessInfo> processes = m_processManager.enumerateProcesses();
    snapshot.processCount = processes.size();

    emit sampleCollected(snapshot, processes);
}
