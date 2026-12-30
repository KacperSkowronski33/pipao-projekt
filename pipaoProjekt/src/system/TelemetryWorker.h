#pragma once

#include <QObject>
#include <QTimer>
#include "src/system/SystemMetricsReader.h"
#include "src/system/ProcessManager.h"
#include "src/domain/Types.h"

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
