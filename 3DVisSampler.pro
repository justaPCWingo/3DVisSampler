QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

LIBS += \
    -lSDL2 \
    -lGLEW \
    -lpthread \
    -ldl \
    -lX11 \
    -lGL


# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Context.cpp \
    ShaderMgr.cpp \
    SampleSet.cpp \
    ExampleGLView.cpp \
    main.cpp \
    MainWindow.cpp \
    renderers/BaseRenderer.cpp \
    renderers/PtCloudPanel.cpp \
    renderers/PtCloudRenderer.cpp

HEADERS += \
    Context.h \
    ShaderMgr.h \
    SampleSet.h \
    ExampleGLView.h \
    GLIncludes.h \
    MainWindow.h \
    renderers/BaseRenderer.h \
    renderers/PtCloudPanel.h \
    renderers/PtCloudRenderer.h

FORMS += \
    MainWindow.ui \
    renderers/PtCloudPanel.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    ../DirVolRenPOC/shaders/DVR.frag \
    ../DirVolRenPOC/shaders/DVR.vert \
    ../DirVolRenPOC/shaders/DVR_dbg.frag \
    ../DirVolRenPOC/shaders/fill.frag \
    ../DirVolRenPOC/shaders/fill.vert \
    ../DirVolRenPOC/shaders/sample.frag
