QT       += core gui openglwidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# DEFINES+= USE_DATA_CHUNKING

linux|unix|macx:LIBS += \
    -lGLEW \
    -lpthread \
    -ldl \
    -lX11 \
    -lGL

# The following win32 should be defined in build settings for local machine.
#win32:INCLUDEPATH+="C:\Users\pwing\Documents\Programming_stuff\OpenGL_supports\glew-2.1.0\include" \
#    "C:\Users\pwing\Documents\Programming_stuff\OpenGL_supports\glm"

#ensure include path for glew
win32:LIBS +=\
    OpenGL32.lib \
    glu32.lib \
    glew32s.lib

win32:DEFINES+=GLEW_STATIC

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Context.cpp \
    GLErrStream.cpp \
    ShaderMgr.cpp \
    SampleSet.cpp \
    ExampleGLView.cpp \
    TemperatureSet.cpp \
    main.cpp \
    MainWindow.cpp \
    renderers/BaseRenderer.cpp \
    renderers/FenceProbePanel.cpp \
    renderers/FenceProbeRenderer.cpp \
    renderers/IsosurfacePanel.cpp \
    renderers/IsosurfacePanel.cpp \
    renderers/IsosurfaceRenderer.cpp \
    renderers/PtCloudPanel.cpp \
    renderers/PtCloudRenderer.cpp \
    renderers/VolRayTraceRenderer.cpp \
    renderers/VolSliceRenderer.cpp \
    renderers/VolumeRenderPanel.cpp \
    renderers/VolumeRenderer.cpp

HEADERS += \
    ../glMapPort/GLIncludes.h \
    Context.h \
    GLErrStream.h \
    ShaderMgr.h \
    SampleSet.h \
    ExampleGLView.h \
    GLIncludes.h \
    MainWindow.h \
    TemperatureSet.h \
    renderers/BaseRenderer.h \
    renderers/FenceProbePanel.h \
    renderers/FenceProbeRenderer.h \
    renderers/IsosurfacePanel.h \
    renderers/IsosurfaceRenderer.h \
    renderers/PtCloudPanel.h \
    renderers/PtCloudRenderer.h \
    renderers/VolRayTraceRenderer.h \
    renderers/VolSliceRenderer.h \
    renderers/VolumeRenderPanel.h \
    renderers/VolumeRenderer.h \
    renderers/renderers.h

FORMS += \
    MainWindow.ui \
    renderers/IsosurfacePanel.ui \
    renderers/FenceProbePanel.ui \
    renderers/PtCloudPanel.ui \
    renderers/VolumeRenderPanel.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    shaders/DVR_dbg.frag \
    shaders/fence.vert \
    shaders/fill.frag \
    shaders/fill.vert \
    shaders/isosurface.frag \
    shaders/raytraceBF.frag \
    shaders/raytraceBF.vert \
    shaders/raytraceDVR.frag \
    shaders/raytraceDVR.vert \
    shaders/sample.frag \
    shaders/sliceDVR.frag \
    shaders/sliceDVR.vert
