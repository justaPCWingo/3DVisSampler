#include "VolRayTraceRenderer.h"
#include "VolumeRenderPanel.h"
#include "../ExampleGLView.h"

VolRayTraceRenderer::VolRayTraceRenderer(ExampleGLView* glView)
    :VolumeRenderer(glView)
    ,_mvLoc(-1)
    ,_invmvLoc(-1)
{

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

void VolRayTraceRenderer::initGL(StateContext *cxt)
{
    _dvrProg = cxt->sMgr.ProgForName("raytraceDVR");
    if (!_dvrProg)
        _dvrProg = cxt->sMgr.LoadShaderProgramSet("raytraceDVR");
    LoadShaderLocations();
    _mvLoc = glGetUniformLocation(_dvrProg,"mvMat");
    _invmvLoc = glGetUniformLocation(_dvrProg,"invMVMat");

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

void VolRayTraceRenderer::SetSampleSteps(unsigned int stepCount)
{
    glUseProgram(_dvrProg);
    glUniform1i(_stepLoc,stepCount);
    glUseProgram(0);
    _glView->update();
}

//void VolRayTraceRenderer::cleanupGL(StateContext *cxt)
//{
//}
