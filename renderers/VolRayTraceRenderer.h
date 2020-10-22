#pragma once

#include "VolumeRenderer.h"


class VolRayTraceRenderer : public VolumeRenderer
{
public:
    VolRayTraceRenderer(ExampleGLView* glView);


    std::string GetLabel() const override;
    std::string GetDescription() const override;
    void initGL(StateContext *cxt) override;
    void drawGL(StateContext *cxt) override;
    //void cleanupGL(StateContext *cxt) override;

    void SetSampleSteps(unsigned int stepCount) override;


protected:

    GLint _mvLoc;
    GLint _invmvLoc;

};

