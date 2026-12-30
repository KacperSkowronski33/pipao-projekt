//#include "mainwindow.h"
#include "src/domain/Types.h"
#include "src/ui/mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    qRegisterMetaType<SystemSnapshot>("SystemSnapshot");
    qRegisterMetaType<QVector<ProcessInfo>>("QVector<ProcessInfo>");
    MainWindow w;
    w.show();
    return a.exec();
}
