#include "VolumeRenderer.h"
#include "BaseRenderer.h"
#include "../ExampleGLView.h"
#include "VolumeRenderPanel.h"

VolumeRenderer::VolumeRenderer(ExampleGLView* glView)
    :BaseRenderer(glView)
    ,_panel(nullptr)
    ,_dvrProg(0)
    ,_mvpLoc(-1)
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
    GLuint loc_vol = glGetUniformLocation(_dvrProg,"volDatas");
    GLuint texes[8] = {GL_TEXTURE0,GL_TEXTURE1,GL_TEXTURE2,GL_TEXTURE3,GL_TEXTURE4,GL_TEXTURE5,GL_TEXTURE6,GL_TEXTURE7};
    glUniform1uiv(loc_vol,10,texes);
    _mvpLoc = glGetUniformLocation(_dvrProg,"mvpMat");
    _minLoc = glGetUniformLocation(_dvrProg,"minVal");
    _maxLoc = glGetUniformLocation(_dvrProg,"maxVal");
    _stepLoc = glGetUniformLocation(_dvrProg,"numSteps");
    _opacLoc = glGetUniformLocation(_dvrProg,"sOpacity");
    _omitOpacLoc = glGetUniformLocation(_dvrProg,"useOmitOpacity");
    _threshLoc = glGetUniformLocation(_dvrProg,"texThresh");
    glUseProgram(0);
}
