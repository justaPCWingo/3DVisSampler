#include "VolRayTraceRenderer.h"
#include "VolumeRenderPanel.h"
#include "../ExampleGLView.h"
#include "../GLErrStream.h"
VolRayTraceRenderer::VolRayTraceRenderer(ExampleGLView* glView)
    :VolumeRenderer(glView)
    ,_oldWidth(0)
    ,_oldHeight(0)
//    ,_mvLoc(-1)
//    ,_invmvLoc(-1)
    ,_bfmvpLoc(-1)
    ,_fTexLoc(-1)
    ,_bTexLoc(-1)
    ,_scrnLoc(-1)
    ,_frameBuff(0)
    //,_depthBuffs{0,0}
    ,_txBuffs{0,0}
    ,_frontBackProg(0)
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

    _frontBackProg = cxt->sMgr.ProgForName("raytraceBF");
    if (!_frontBackProg)
        _frontBackProg = cxt->sMgr.LoadShaderProgramSet("raytraceBF");

    LoadShaderLocations();
//    _mvLoc = glGetUniformLocation(_dvrProg,"mvMat");
//    _invmvLoc = glGetUniformLocation(_dvrProg,"invMVMat");

    _bfmvpLoc = glGetUniformLocation(_frontBackProg,"mvpMat");
    _fTexLoc = glGetUniformLocation(_dvrProg,"frontTex");
    _bTexLoc = glGetUniformLocation(_dvrProg,"backTex");
    _scrnLoc = glGetUniformLocation(_dvrProg,"screenSize");

    resizeGL(cxt);
    BaseRenderer::initGL(cxt);
}

void VolRayTraceRenderer::drawGL(StateContext *cxt)
{
//    glm::mat4 mvMat = cxt->viewMat*cxt->mdlMat;
//    glm::mat4 invMVMat = glm::inverse(mvMat);
     GLint existBuffer;
     glGetIntegerv(GL_FRAMEBUFFER_BINDING, &existBuffer);

    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);

    //draw predefined cube
    glBindVertexArray(cxt->vao[CUBE_VAO]);
    ASSERT_GL("Pre framebuff");

    //first pass: find depth coords
    glBindFramebuffer(GL_FRAMEBUFFER,_frameBuff);
    glDisable(GL_DEPTH_TEST);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_BLEND);
    glViewport(0,0,cxt->pxWidth,cxt->pxHeight);
    glClear(GL_COLOR_BUFFER_BIT);
    glUseProgram(_frontBackProg);
    glUniformMatrix4fv(_bfmvpLoc,1,GL_FALSE,glm::value_ptr(cxt->mvpMat));
    glDrawElements(GL_TRIANGLE_FAN,30,GL_UNSIGNED_INT,0);
    glBindFramebuffer(GL_FRAMEBUFFER,existBuffer);
    ASSERT_GL("Post framebuff");
    glEnable(GL_DEPTH_TEST);

    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);

    //second pass: do DVR
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D,_txBuffs[BF_FRONT]);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D,_txBuffs[BF_BACK]);
    glViewport(0,0,cxt->pxWidth,cxt->pxHeight);
    ASSERT_GL("p1");
    glUseProgram(_dvrProg);
    glUniform1i(_fTexLoc,1);
    glUniform1i(_bTexLoc,2);
    ASSERT_GL("p2");
    glUniformMatrix4fv(_mvpLoc,1,GL_FALSE,glm::value_ptr(cxt->mvpMat));
    ASSERT_GL("p3");

//    glUniformMatrix4fv(_mvLoc,1,GL_FALSE,glm::value_ptr(mvMat));
//    glUniformMatrix4fv(_invmvLoc,1,GL_FALSE,glm::value_ptr(invMVMat));
    glDrawElements(GL_TRIANGLE_FAN,30,GL_UNSIGNED_INT,0);
    ASSERT_GL("p4");


    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    ASSERT_GL("Draw done");
}

void VolRayTraceRenderer::resizeGL(StateContext *cxt)
{
    if (cxt->pxHeight!=_oldHeight || cxt->pxWidth!=_oldWidth)
    {
        _oldHeight = cxt->pxHeight;
        _oldWidth = cxt->pxWidth;

        ASSERT_GL("FB Config start");
        glDeleteFramebuffers(1,&_frameBuff);
        glDeleteTextures(BF_COUNT,_txBuffs);
        //glDeleteRenderbuffers(BF_COUNT,_depthBuffs);

        glGenFramebuffers(1,&_frameBuff);
        glBindFramebuffer(GL_FRAMEBUFFER,_frameBuff);

        glGenTextures(BF_COUNT,_txBuffs);
        //glGenRenderbuffers(BF_COUNT,_depthBuffs);

        for(GLuint i=0; i<BF_COUNT;++i)
        {
            //std::cout<<"Loading texture: "<<_txBuffs[i]<<std::endl;
            glBindTexture(GL_TEXTURE_2D,_txBuffs[i]);
            glTexImage2D(GL_TEXTURE_2D, 0,GL_RGB, cxt->pxWidth, cxt->pxHeight, 0,GL_RGB, GL_UNSIGNED_BYTE, nullptr);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glBindTexture(GL_TEXTURE_2D,0);
        }

        //bind front and back textures to framebuffer
        glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,_txBuffs[BF_FRONT],0);
        glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT1,GL_TEXTURE_2D,_txBuffs[BF_BACK],0);
        GLenum attaches[] = {GL_COLOR_ATTACHMENT0,GL_COLOR_ATTACHMENT1};
        glDrawBuffers(2,attaches);
        if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
            throw std::exception();
        glBindFramebuffer(GL_FRAMEBUFFER,0);

        glUseProgram(_dvrProg);
        glUniform2f(_scrnLoc,cxt->pxWidth,cxt->pxHeight);
        glUseProgram(0);

    }
}

void VolRayTraceRenderer::SetSampleSteps(unsigned int stepCount)
{
    glUseProgram(_dvrProg);
    glUniform1i(_stepLoc,stepCount);
    glUseProgram(0);
    _glView->update();
}

void VolRayTraceRenderer::cleanupGL(StateContext *cxt)
{
}
