QT       += core gui charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    src\ui\mainwindow.cpp \
    src\services\DataController.cpp \
    src\system\ProcessManager.cpp \
    src\system\SystemMetricsReader.cpp \
    src\system\TelemetryWorker.cpp \

HEADERS += \
    src\services\DataController.h \
    src\domain\Types.h \
    src\ui\mainwindow.h \
    src\system\ProcessManager.h \
    src\system\SystemMetricsReader.h \
    src\system\TelemetryWorker.h \
    src\system\TelemetryWorker.h.cpp \

FORMS += \
    src\ui\mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
