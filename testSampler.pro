QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

DEFINES+= ASSERT_GL_ERR

SOURCES += \
    SampleSet.cpp \
    testMain.cpp \
    TestSet.cpp \

    
HEADERS += \
    SampleSet.h \
    TestSet.h \

