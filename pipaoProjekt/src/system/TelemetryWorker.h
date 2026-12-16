#pragma once

#include <QObject>
#include <QTimer>
#include "Types.h"
#include "SystemMetricsReader.h"
#include "ProcessManager.h"

class TelemetryWorker : public QObject {
    Q_OBJECT

public:
    explicit TelemetryWorker(QObject* parent = nullptr);

    SystemInfo fetchSystemInfo() const;

public slots:
    void start(int intervalMs);
    void stop();

signals:
    void sampleCollected(const SystemSnapshot& snapshot, const QVector<ProcessInfo>& processes);

private slots:
    void collectMetrics();

private:
    QTimer* m_timer = nullptr;
    SystemMetricsReader m_metricsReader;
    ProcessManager m_processManager;
};
