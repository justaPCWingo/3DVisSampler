#ifndef ISOSURFACERENDERER_H
#define ISOSURFACERENDERER_H

#include "BaseRenderer.h"

class IsosurfacePanel;

class IsosurfaceRenderer : public BaseRenderer
{
public:
    IsosurfaceRenderer(ExampleGLView* glView);

    std::string GetLabel() const override;
    std::string GetDescription() const override;
    QWidget* GetPanel(QWidget* parent) override;

    void initGL(StateContext *cxt) override;
    void drawGL(StateContext *cxt) override;
    void cleanupGL(StateContext *cxt) override;

    void resizeGL(StateContext* cxt) override;

    void setUseShading(bool useShad);
    void setFiltVal(float value);

protected:
    IsosurfacePanel* _panel;

    enum { BF_FRONT=0,BF_BACK,BF_COUNT};
    GLuint _oldWidth;
    GLuint _oldHeight;

    GLint _normLoc;
    GLint _valLoc;
    GLint _tolLoc;
    GLint _bfmvpLoc;
    GLint _isomvpLoc;
    GLint _fTexLoc;
    GLint _bTexLoc;
    GLint _scrnLoc;
    GLint _shadLoc;

    GLuint _frameBuff;
    //GLuint _depthBuffs[2];
    GLuint _txBuffs[BF_COUNT];
    GLuint _isosurfProg;
    GLuint _frontBackProg;
};

#endif // ISOSURFACERENDERER_H
