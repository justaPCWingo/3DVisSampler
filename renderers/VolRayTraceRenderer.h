#pragma once

#include "BaseRenderer.h"

class VolumeRenderPanel;

class VolRayTraceRenderer : public BaseRenderer
{
public:
    VolRayTraceRenderer(ExampleGLView* glView);

    void SetMinValue(float value);
    void SetMaxValue(float value);
    void SetSampleSteps(unsigned int stepCount);
    void SetOpacity(float opac);
    void SetUseOmitOpacity(bool use);

    std::string GetLabel() const override;
    QWidget *GetPanel(QWidget *parent) override;
    std::string GetDescription() const override;
    void initGL(StateContext *cxt) override;
    void drawGL(StateContext *cxt) override;
    //void cleanupGL(StateContext *cxt) override;


protected:
    VolumeRenderPanel* _panel;
    GLuint _dvrProg;
    GLint _mvpLoc;
    GLint _mvLoc;
    GLint _invmvLoc;
    GLint _minLoc;
    GLint _maxLoc;
    GLint _stepLoc;
    GLint _opacLoc;
    GLint _omitOpacLoc;
};

