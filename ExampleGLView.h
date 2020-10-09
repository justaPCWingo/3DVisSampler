#pragma once
#include "GLIncludes.h"
#include <QOpenGLWidget>
#include "Context.h"

class ExampleGLView : public QOpenGLWidget
{
public:
    ExampleGLView(QWidget *parent=nullptr, Qt::WindowFlags f=Qt::WindowFlags());

    void ResetPosition();

    // QOpenGLWidget interface
protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

    void DrawCage();

    void UpdateXStep(const float & step);
    void UpdateYStep(const float & step);
    void UpdateZStep(const float & step);
    void UpdateStep(const glm::vec3 &step);
    void RelativeMdlRot(const glm::quat & axis);
    void CameraMdlRot(const glm::quat & axis);
    void UpdateXRot(float deg);
    void UpdateYRot(float deg);
    void UpdateZRot(float deg);


    StateContext _cxt;

    bool _mouseDown;
    glm::vec2 _dragAnchor;
/*
# interaction stuff
def mouseMoveEvent(self, event):

    # as long as tracking is DISABLED, move is only called when dragging.
    # no need to check state.

    if self._dragAnchor is not None:
        #translate
        start = glm.vec4(float(self._dragAnchor.x()),float(self._dragAnchor.y()),0.,1.)
        finish = glm.vec4(float(event.x()),float(event.y()),0.,1.)
        bRect = self._scene.GetGLExtents()
        width = bRect.width
        height = bRect.height
        start.x = -((2 * (width - start.x) / width) - 1)
        start.y = (2 * (height - start.y) / height) - 1
        finish.x = -((2 * (width - finish.x) / width) - 1)
        finish.y = (2 * (height - finish.y) / height) - 1

        if event.buttons() & Qt.LeftButton:
            self._scene.DistanceForTranslate(start,finish)
            self._dragAnchor = event.pos()
        elif event.buttons() & Qt.RightButton:
            self._scene.drawRubberBand = True
            self._scene.updateRubberBand(start,finish)
            self.update()
    else:
        self._dragAnchor = event.pos()


def mouseReleaseEvent(self, event):

    if event.button() == Qt.RightButton:
        self._scene.drawRubberBand=False

        # Todo: work out kinks in centering on box zoom
        # find aspect ratio of screen
        bwidth = abs(self._dragAnchor.x()-event.pos().x())
        bheight = abs(self._dragAnchor.y() - event.pos().y())
        center=np.array([ (self._dragAnchor.x()+event.pos().x()) / 2,
                          (self._dragAnchor.y()+event.pos().y()) / 2,
                          0.,],dtype=np.float32)
        center[0] = ((2 * (self.width() - float(center[0])) / self.width()) - 1)
        center[1] = ((2 * (self.height() - float(center[1])) / self.height()) - 1)
        wAspect = self.width()/ bwidth
        hAspect = self.height()/ bheight
        asp = min(wAspect,hAspect)
        center[0]*=asp
        center[1]*=-asp
        self._scene.TranslateTo(center)
        self._scene.MultiplyZoom(asp)

        self._dragAnchor=None
        return

    if self._dragAnchor is None and self._scene.allowPicking:

        try:
            # bRect = self.rect()
            # nx = (event.x() - bRect.left())/bRect.width()
            # ny = 1.0 - ((event.y()-bRect.top())/bRect.height())f
            # pId = self._scene.doMousePick(nx,ny)
            pos = self.mapFromGlobal(QCursor.pos())
            pId = self._scene.doMousePick(pos.x(), pos.y())
            if pId is not None:
                self._scene.ToggleLayerSelect(*pId)

                self.selectionpicked.emit(*pId)
            self.update()
        except GLError as err:
            if self.GLDrawErrHandler is not None:
                self.GLDrawErrHandler("Picking error", 'Error during pick: {}'.format(err))
            else:
                raise


    self._dragAnchor=None

def wheelEvent(self,event):
    # do zoom
    step = 1

    if event.modifiers() & Qt.ShiftModifier:
        step = 0.25 if event.modifiers() & Qt.ControlModifier else 0.5
    self._scene.IncrementZoom(event.angleDelta().y() > 0, step)
*/


};

