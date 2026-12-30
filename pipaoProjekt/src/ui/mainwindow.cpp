#include "src/ui/mainwindow.h"
#include "src/services/DataController.h"
#include "ui_MainWindow.h"
#include "src/services/DataController.h"
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    m_controller = new DataController(this);
    connect(m_controller, &DataController::metricsReady,
        this, &MainWindow::onMetricsUpdated);

    m_controller->startMonitoring(1000);

    ui->stackedWidget->setCurrentIndex(0);

    connect(ui->btnDashboard, &QPushButton::clicked, this, [this]() {
        ui->stackedWidget->setCurrentIndex(0);
    });

    connect(ui->btnPid, &QPushButton::clicked, this, [this]() {
        ui->stackedWidget->setCurrentIndex(1);
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onMetricsUpdated(const SystemSnapshot& snapshot) {
    const double ramPercent = (snapshot.ramTotalMB > 0.0)
        ? (snapshot.ramUsedMB / snapshot.ramTotalMB) * 100.0
        : 0.0;
}
