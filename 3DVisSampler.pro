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
    GLErrStream.cpp \
    ShaderMgr.cpp \
    SampleSet.cpp \
    ExampleGLView.cpp \
    main.cpp \
    MainWindow.cpp \
    renderers/BaseRenderer.cpp \
    renderers/FenceProbePanel.cpp \
    renderers/FenceProbeRenderer.cpp \
    renderers/PtCloudPanel.cpp \
    renderers/PtCloudRenderer.cpp \
    renderers/VolRayTracePanel.cpp \
    renderers/VolRayTraceRenderer.cpp

HEADERS += \
    Context.h \
    GLErrStream.h \
    ShaderMgr.h \
    SampleSet.h \
    ExampleGLView.h \
    GLIncludes.h \
    MainWindow.h \
    renderers/BaseRenderer.h \
    renderers/FenceProbePanel.h \
    renderers/FenceProbeRenderer.h \
    renderers/PtCloudPanel.h \
    renderers/PtCloudRenderer.h \
    renderers/VolRayTracePanel.h \
    renderers/VolRayTraceRenderer.h \
    renderers/renderers.h

FORMS += \
    MainWindow.ui \
    renderers/FenceProbePanel.ui \
    renderers/PtCloudPanel.ui \
    renderers/VolRayTracePanel.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    shaders/DVR.frag \
    shaders/DVR.vert \
    shaders/DVR_dbg.frag \
    shaders/fence.vert \
    shaders/fill.frag \
    shaders/fill.vert \
    shaders/sample.frag
