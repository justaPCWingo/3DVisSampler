#include "VolRayTraceRenderer.h"
#include "VolumeRenderPanel.h"
#include "../ExampleGLView.h"

VolRayTraceRenderer::VolRayTraceRenderer(ExampleGLView* glView)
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

void VolRayTraceRenderer::SetMinValue(float value)
{
    glUseProgram(_dvrProg);
    glUniform1f(_minLoc,value);
    glUseProgram(0);
    _glView->update();

}

void VolRayTraceRenderer::SetMaxValue(float value)
{
    glUseProgram(_dvrProg);
    glUniform1f(_maxLoc,value);
    glUseProgram(0);
    _glView->update();

}

void VolRayTraceRenderer::SetSampleSteps(unsigned int stepCount)
{
    glUseProgram(_dvrProg);
    glUniform1i(_stepLoc,stepCount);
    glUseProgram(0);
    _glView->update();
}

void VolRayTraceRenderer::SetOpacity(float opac)
{
    glUseProgram(_dvrProg);
    glUniform1f(_opacLoc,opac);
    glUseProgram(0);
    _glView->update();
}

void VolRayTraceRenderer::SetUseOmitOpacity(bool use)
{
    glUseProgram(_dvrProg);
    glUniform1i(_omitOpacLoc,use);
    glUseProgram(0);
    _glView->update();
}

std::string VolRayTraceRenderer::GetLabel() const
{
    return "Raytrace Volume Rendering";
}

std::string VolRayTraceRenderer::GetDescription() const
{
    return "Direct Volume Rendering (DVR) is any method of rendering that targets a volume "
            "instead of a surface. This approach uses raytracing, which involves sampling the "
            "data volume along rays emitting from the \"camera's\" view and passing straight "
            "through the data volume. Note that this implementation will not properly render from "
           "the interior of the volume, but this is something that can be implemented.";
}

QWidget *VolRayTraceRenderer::GetPanel(QWidget *parent)
{
    _panel = new VolumeRenderPanel(this,parent);
    return _panel;
}

void VolRayTraceRenderer::initGL(StateContext *cxt)
{
    _dvrProg = cxt->sMgr.ProgForName("raytraceDVR");
    if (!_dvrProg)
        _dvrProg = cxt->sMgr.LoadShaderProgramSet("raytraceDVR");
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

    BaseRenderer::initGL(cxt);
}

void VolRayTraceRenderer::drawGL(StateContext *cxt)
{
    glm::mat4 mvMat = cxt->viewMat*cxt->mdlMat;
    glm::mat4 invMVMat = glm::inverse(mvMat);

    glEnable(GL_DEPTH_TEST);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);

    //draw predefined cube
    glBindVertexArray(cxt->vao[CUBE_VAO]);

    glUseProgram(_dvrProg);
    glUniformMatrix4fv(_mvpLoc,1,GL_FALSE,glm::value_ptr(cxt->mvpMat));
    glUniformMatrix4fv(_mvLoc,1,GL_FALSE,glm::value_ptr(mvMat));
    glUniformMatrix4fv(_invmvLoc,1,GL_FALSE,glm::value_ptr(invMVMat));
    glDrawElements(GL_TRIANGLE_FAN,30,GL_UNSIGNED_INT,0);

    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
}

//void VolRayTraceRenderer::cleanupGL(StateContext *cxt)
//{
//}
