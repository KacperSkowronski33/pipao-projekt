#pragma once

#include <QObject>
#include <QThread>
#include "src/domain/Types.h"

class TelemetryWorker;

class DataController : public QObject {
    Q_OBJECT

public:
    explicit DataController(QObject* parent = nullptr);
    ~DataController() override;

    void startMonitoring(int intervalMs = 1000);
    void stopMonitoring();

signals:
    void metricsReady(const SystemSnapshot& snapshot);
    void processesReady(const QVector<ProcessInfo>& processes);

    void requestWorkerStart(int intervalMs);
    void requestWorkerStop();

private slots:
    void handleNewSample(const SystemSnapshot& snapshot, const QVector<ProcessInfo>& processes);

private:
    QThread* m_workerThread = nullptr;
    TelemetryWorker* m_worker = nullptr;
};
