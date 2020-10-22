#pragma once

#include "BaseRenderer.h"

class VolumeRenderPanel;

class VolumeRenderer : public BaseRenderer
{
public:
    VolumeRenderer(ExampleGLView* glView);

    void SetMinValue(float value);
    void SetMaxValue(float value);
    virtual void SetSampleSteps(unsigned int stepCount) {};
    void SetOpacity(float opac);
    void SetUseOmitOpacity(bool use);
    QWidget *GetPanel(QWidget *parent) override;

protected:

    void LoadShaderLocations();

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

