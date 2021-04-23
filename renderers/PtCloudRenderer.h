#pragma once

#include "BaseRenderer.h"

class PtCloudPanel;

class PtCloudRenderer : public BaseRenderer
{
public:
    PtCloudRenderer(ExampleGLView* glView);

    std::string GetLabel() const override;
    QWidget *GetPanel(QWidget* parent) override;
    std::string GetDescription() const override;

    void initGL(StateContext *cxt) override;
    void drawGL(StateContext *cxt) override;
    void cleanupGL(StateContext *cxt) override;

    void SetMinValue(float value);
    void SetMaxValue(float value);
    void UseJitter(bool use);

private:

    void GeneratePts(StateContext * cxt,const float & hExt,const unsigned int & steps);

    PtCloudPanel* _panel;
    GLuint _ptSampleCount;
    GLuint _ptVao;
    GLuint _ptBuff;
    GLuint _ptSampleProg;
    GLint _mvpLoc;
    GLint _minLoc;
    GLint _maxLoc;
    GLint _jitterLoc;
    GLint _lbbLoc;
    GLint _rtfLoc;

};

