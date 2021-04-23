#pragma once
#include "GLIncludes.h"
#include <QOpenGLWidget>
#include "Context.h"
#include "renderers/BaseRenderer.h"
#include "SampleSet.h"

class ExampleGLView : public QOpenGLWidget
{
public:
    ExampleGLView(QWidget *parent=nullptr, Qt::WindowFlags f=Qt::WindowFlags());

    void ResetPosition();

    bool drawCage() const;
    void drawCage(const bool & d);

    bool useLerp() const;
    void useLerp(const bool & ul);

    void SetRenderer(BaseRenderer* rndr);

    void UpdateXStep(const float & step);
    void UpdateYStep(const float & step);
    void UpdateZStep(const float & step);

    void UpdateXRot(float deg);
    void UpdateYRot(float deg);
    void UpdateZRot(float deg);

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
    GLuint LoadSampleSet(SampleSet & samples);
    std::vector<GLuint> SampleOctetToTex(Octifier & sampleGen,GLuint baseTexture);
    std::vector<float*> SampleOctetToVals(Octifier & sampleGen);

    void UpdateStep(const glm::vec3 &step);
    void RelativeMdlRot(const glm::quat & axis);
    void CameraMdlRot(const glm::quat & axis);

    StateContext _cxt;

    bool _mouseDown;
    bool _drawCage;
    glm::vec2 _dragAnchor;

    BaseRenderer* _activeRenderer;

};

