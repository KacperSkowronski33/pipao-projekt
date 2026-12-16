#include "DataController.h"
#include "system/TelemetryWorker.h"

DataController::DataController(QObject* parent)
    : QObject(parent) {
    m_workerThread = new QThread(this);

    m_worker = new TelemetryWorker();
    m_worker->moveToThread(m_workerThread);

    connect(m_workerThread, &QThread::finished, m_worker, &QObject::deleteLater);

    connect(this, &DataController::requestWorkerStart, m_worker, &TelemetryWorker::start);
    connect(this, &DataController::requestWorkerStop, m_worker, &TelemetryWorker::stop);
    connect(m_worker, &TelemetryWorker::sampleCollected, this, &DataController::handleNewSample);

    m_workerThread->start();
}

DataController::~DataController() {
    stopMonitoring();
    m_workerThread->quit();
    m_workerThread->wait(); 
}

void DataController::startMonitoring(int intervalMs) {
    emit requestWorkerStart(intervalMs);
}

void DataController::stopMonitoring() {
    emit requestWorkerStop();
}

void DataController::handleNewSample(const SystemSnapshot& snapshot, const QVector<ProcessInfo>& processes) {
    emit metricsReady(snapshot);
    emit processesReady(processes);
}
