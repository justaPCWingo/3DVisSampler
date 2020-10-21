#include "VolumeRenderer.h"
#include "BaseRenderer.h"
#include "../ExampleGLView.h"
#include "VolumeRenderPanel.h"

VolumeRenderer::VolumeRenderer(ExampleGLView* glView)
    :BaseRenderer(glView)
    ,_panel(nullptr)
    ,_dvrProg(0)
    ,_mvpLoc(-1)
    ,_mvLoc(-1)
    ,_invmvLoc(-1)
    ,_minLoc(-1)
    ,_maxLoc(-1)
    ,_stepLoc(-1)
    ,_omitOpacLoc(-1)
{

}

void VolumeRenderer::SetMinValue(float value)
{
    glUseProgram(_dvrProg);
    glUniform1f(_minLoc,value);
    glUseProgram(0);
    _glView->update();

}

void VolumeRenderer::SetMaxValue(float value)
{
    glUseProgram(_dvrProg);
    glUniform1f(_maxLoc,value);
    glUseProgram(0);
    _glView->update();

}

void VolumeRenderer::SetSampleSteps(unsigned int stepCount)
{
    glUseProgram(_dvrProg);
    glUniform1i(_stepLoc,stepCount);
    glUseProgram(0);
    _glView->update();
}

void VolumeRenderer::SetOpacity(float opac)
{
    glUseProgram(_dvrProg);
    glUniform1f(_opacLoc,opac);
    glUseProgram(0);
    _glView->update();
}

void VolumeRenderer::SetUseOmitOpacity(bool use)
{
    glUseProgram(_dvrProg);
    glUniform1i(_omitOpacLoc,use);
    glUseProgram(0);
    _glView->update();
}

QWidget *VolumeRenderer::GetPanel(QWidget *parent)
{
    _panel = new VolumeRenderPanel(this,parent);
    return _panel;
}

void VolumeRenderer::LoadShaderLocations()
{
    glUseProgram(_dvrProg);
    GLuint loc_vol = glGetUniformLocation(_dvrProg,"volData");
    glUniform1i(loc_vol,0);
    _mvpLoc = glGetUniformLocation(_dvrProg,"mvpMat");
    _mvLoc = glGetUniformLocation(_dvrProg,"mvMat");
    _invmvLoc = glGetUniformLocation(_dvrProg,"invMVMat");
    _minLoc = glGetUniformLocation(_dvrProg,"minVal");
    _maxLoc = glGetUniformLocation(_dvrProg,"maxVal");
    _stepLoc = glGetUniformLocation(_dvrProg,"numSteps");
    _opacLoc = glGetUniformLocation(_dvrProg,"sOpacity");
    _omitOpacLoc = glGetUniformLocation(_dvrProg,"useOmitOpacity");
    glUseProgram(0);
}
