#pragma once

#include <QObject>
#include <QTimer>
#include "Types.h"

class TelemetryWorker : public QObject {
    Q_OBJECT

public:
    explicit TelemetryWorker(QObject* parent = nullptr);

public slots:
    void start(int intervalMs);
    void stop();

signals:
    void sampleCollected(const SystemSnapshot& snapshot, const QVector<ProcessInfo>& processes);

private slots:
    void collectMetrics();

private:
    void readRamUsage(double& usedMB, double& totalMB) const;
    double readCpuUsage();      
    double readDiskActivity(); 

    QTimer* m_timer = nullptr;
};
