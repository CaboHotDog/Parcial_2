QT       += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets printsupport

CONFIG += c++17
QMAKE_CXXFLAGS += -Wa,-mbig-obj

# --- QCustomPlot ---
INCLUDEPATH += C:/QCEPESITO
SOURCES += C:/QCEPESITO/qcustomplot.cpp
HEADERS += C:/QCEPESITO/qcustomplot.h

# --- muParser DLL ---
INCLUDEPATH += C:/QCEPESITO
LIBS += -LC:/QCEPESITO -lmuParserDLL

# --- Archivos de tu proyecto ---
SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    mainwindow.h

FORMS += mainwindow.ui
