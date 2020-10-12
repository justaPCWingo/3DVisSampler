#pragma once

#include "BaseRenderer.h"

class FenceProbePanel;

enum
{
    X_PROBE=0,
    Y_PROBE,
    Z_PROBE
};

class FenceProbeRenderer : public BaseRenderer
{

public:
    FenceProbeRenderer(ExampleGLView* glView);

    virtual ~FenceProbeRenderer();
    void updateProbePosition(const float val, const int ind);

    void SetMinValue(float value);
    void SetMaxValue(float value);

    // BaseRenderer interface
public:
    std::string GetLabel() const override;
    QWidget *GetPanel(QWidget *parent) override;
    std::string GetDescription() const override;
    void initGL(StateContext* cxt) override;
    void drawGL(StateContext *cxt) override;
    void cleanupGL(StateContext *cxt) override;


protected:
    FenceProbePanel* _panel;
    GLuint _fenceVao;
    GLuint _fenceBuffs[2];
    GLuint _fenceProg;
    GLint _mvpLoc;
    GLint _xyzLocs[3];
    GLint _minLoc;
    GLint _maxLoc;
    GLint _outlineLoc;

};

