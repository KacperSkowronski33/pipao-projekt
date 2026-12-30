#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "src/domain/Types.h"
#include "ui_MainWindow.h"


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class DataController;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onMetricsUpdated(const SystemSnapshot& snapshot);

private:
    Ui::MainWindow *ui;
    DataController* m_controller = nullptr;
};
#endif // MAINWINDOW_H
