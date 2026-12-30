#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "DataController.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    m_controller = new DataController(this);
    connect(m_controller, &DataController::metricsReady,
        this, &MainWindow::onMetricsUpdated);

    m_controller->startMonitoring(1000);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onMetricsUpdated(const SystemSnapshot& snapshot) {
    const double ramPercent = (snapshot.ramTotalMB > 0.0)
        ? (snapshot.ramUsedMB / snapshot.ramTotalMB) * 100.0
        : 0.0;

    ui->ramLbl->setText(
        QString("CPU: %1% | RAM: %2 / %3 MB (%4%) | Dysk: %5% | Procesy: %6")
        .arg(snapshot.cpuUsagePercent, 0, 'f', 1)
        .arg(snapshot.ramUsedMB, 0, 'f', 0)
        .arg(snapshot.ramTotalMB, 0, 'f', 0)
        .arg(ramPercent, 0, 'f', 1)
        .arg(snapshot.diskActivityPercent, 0, 'f', 1)
        .arg(snapshot.processCount)
    );
}
