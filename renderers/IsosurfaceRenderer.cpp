#include "IsosurfaceRenderer.h"
#include "BaseRenderer.h"
#include "../ExampleGLView.h"
#include "IsosurfacePanel.h"

#include "../GLErrStream.h"

inline glm::mat3 GetRotMat3(const glm::mat4 & mat)
{
    glm::mat3 ret;
    for (int a=0;a<3;++a)
        for (int b=0;b<3;++b)
            ret[a][b]=mat[a][b];
    return ret;
}
IsosurfaceRenderer::IsosurfaceRenderer(ExampleGLView* glView)
    :BaseRenderer(glView)
    ,_panel(nullptr)
    ,_oldWidth(0)
    ,_oldHeight(0)
    ,_normLoc(-1)
    ,_valLoc(-1)
    ,_tolLoc(-1)
    ,_bfmvpLoc(-1)
    ,_isomvpLoc(-1)
    ,_fTexLoc(-1)
    ,_bTexLoc(-1)
    ,_scrnLoc(-1)
    ,_shadLoc(-1)
    ,_frameBuff(0)
    ,_txBuffs{0,0}
    ,_isosurfProg(0)
    ,_frontBackProg(0)
{

}

std::string IsosurfaceRenderer::GetLabel() const
{
    return "Isosurface Volume Rendering";
}

std::string IsosurfaceRenderer::GetDescription() const
{
    return "An isosurface is a surface which corresponds to the region or "
           "boundary where all values are equivalent. The base implementation "
           "is similar to that used in \"Raytrace Volume Rendering\", only the "
           "raytrace is stopped when a target value is encountered (within a tolerance). "
           "Normals for diffuse shading are dynamically calculated by observing the dxyz/dv "
           "by sampling neighboring steps next to the target point.";
}

QWidget *IsosurfaceRenderer::GetPanel(QWidget *parent)
{
    _panel = new IsosurfacePanel(this,parent);
    return _panel;
}

void IsosurfaceRenderer::initGL(StateContext *cxt)
{
    _isosurfProg = cxt->sMgr.ProgForName("isosurface");
    if (!_isosurfProg)
        _isosurfProg = cxt->sMgr.LoadShaderProgram("isosurface","raytraceDVR.vert","isosurface.frag");

    _frontBackProg = cxt->sMgr.ProgForName("raytraceBF");
    if (!_frontBackProg)
        _frontBackProg = cxt->sMgr.LoadShaderProgramSet("raytraceBF");

    ASSERT_GL("Pre Get Locs");

    _bfmvpLoc = glGetUniformLocation(_frontBackProg,"mvpMat");

    _normLoc= glGetUniformLocation(_isosurfProg,"normMat");
    _valLoc= glGetUniformLocation(_isosurfProg,"selectVal");
    _tolLoc=glGetUniformLocation(_isosurfProg,"tolerance");
    _shadLoc=glGetUniformLocation(_isosurfProg,"useShading");
    _isomvpLoc=glGetUniformLocation(_isosurfProg,"mvpMat");
    _fTexLoc = glGetUniformLocation(_isosurfProg,"frontTex");
    _bTexLoc = glGetUniformLocation(_isosurfProg,"backTex");
    _scrnLoc = glGetUniformLocation(_isosurfProg,"screenSize");

    GLuint loc_vol = glGetUniformLocation(_isosurfProg,"volData");
    glUseProgram(_isosurfProg);
    glUniform1i(loc_vol,0);
    glUseProgram(0);

    resizeGL(cxt);
    BaseRenderer::initGL(cxt);

    ASSERT_GL("Post Get Locs");
}

void IsosurfaceRenderer::drawGL(StateContext *cxt)
{
    GLint existBuffer;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &existBuffer);

   glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
   glEnable(GL_BLEND);
   ASSERT_GL("Pre VAO");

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
   glUseProgram(_isosurfProg);
   glUniform1i(_fTexLoc,1);
   glUniform1i(_bTexLoc,2);
   ASSERT_GL("p2");
   glUniformMatrix4fv(_isomvpLoc,1,GL_FALSE,glm::value_ptr(cxt->mvpMat));
   ASSERT_GL("p2.5");
   glm::mat3 nMat=GetRotMat3(cxt->mdlMat);
   glUniformMatrix3fv(_normLoc,1,GL_FALSE,glm::value_ptr(nMat));
   ASSERT_GL("p3");

//    glUniformMatrix4fv(_mvLoc,1,GL_FALSE,glm::value_ptr(mvMat));
//    glUniformMatrix4fv(_invmvLoc,1,GL_FALSE,glm::value_ptr(invMVMat));
   glActiveTexture(GL_TEXTURE0);
   glBindTexture(GL_TEXTURE_3D,cxt->dataTexes[0]);
   glDrawElements(GL_TRIANGLE_FAN,30,GL_UNSIGNED_INT,0);
   ASSERT_GL("p4");


   glDisable(GL_BLEND);
   glDisable(GL_DEPTH_TEST);
   ASSERT_GL("Draw done");
}

void IsosurfaceRenderer::cleanupGL(StateContext *cxt)
{
    glDeleteFramebuffers(1,&_frameBuff);
    glDeleteTextures(BF_COUNT,_txBuffs);

}

void IsosurfaceRenderer::resizeGL(StateContext *cxt)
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

        glUseProgram(_isosurfProg);
        glUniform2f(_scrnLoc,cxt->pxWidth,cxt->pxHeight);
        glUseProgram(0);

    }
}

void IsosurfaceRenderer::setUseShading(bool useShad)
{
    glUseProgram(_isosurfProg);
    glUniform1i(_shadLoc,useShad);
    _glView->update();
}

void IsosurfaceRenderer::setFiltVal(float value)
{
    glUseProgram(_isosurfProg);
    glUniform1f(_valLoc,value);
    _glView->update();
}
