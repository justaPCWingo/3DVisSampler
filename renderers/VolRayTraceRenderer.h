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
    void cleanupGL(StateContext *cxt) override;

    void resizeGL(StateContext* cxt) override;

    void SetSampleSteps(unsigned int stepCount) override;


protected:

    enum { BF_FRONT=0,BF_BACK,BF_COUNT};
    GLuint _oldWidth;
    GLuint _oldHeight;

//    GLint _mvLoc;
//    GLint _invmvLoc;
    GLint _bfmvpLoc;
    GLint _fTexLoc;
    GLint _bTexLoc;
    GLint _scrnLoc;

    GLuint _frameBuff;
    //GLuint _depthBuffs[2];
    GLuint _txBuffs[BF_COUNT];
    GLuint _frontBackProg;

};

