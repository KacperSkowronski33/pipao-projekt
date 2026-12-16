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
    const double percent = (snapshot.ramTotalMB > 0.0)
        ? (snapshot.ramUsedMB / snapshot.ramTotalMB) * 100.0
        : 0.0;
   
    ui->ramLbl->setText(
        QString("RAM: %1 / %2 MB (%3%)")
        .arg(snapshot.ramUsedMB, 0, 'f', 1)
        .arg(snapshot.ramTotalMB, 0, 'f', 1)
        .arg(percent, 0, 'f', 1)
    );
}