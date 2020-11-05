#include "FenceProbeRenderer.h"
#include "FenceProbePanel.h"
#include "GLErrStream.h"
#include "ExampleGLView.h"

FenceProbeRenderer::FenceProbeRenderer(ExampleGLView* glView)
    :BaseRenderer(glView)
    ,_panel(nullptr)
    ,_fenceVao(0)
    ,_fenceBuffs{0,0}
    ,_fenceProg(0)
    ,_mvpLoc(-1)
    ,_xyzLocs{-1,-1,-1}
    ,_minLoc(-1)
    ,_maxLoc(-1)
    ,_outlineLoc(-1)
{

}

FenceProbeRenderer::~FenceProbeRenderer()
{
    delete _panel;
}

void FenceProbeRenderer::updateProbePosition(const float val, const int ind)
{
    glUseProgram(_fenceProg);
    glUniform1f(_xyzLocs[ind],val);
    glUseProgram(0);

    _glView->update();
}

void FenceProbeRenderer::SetMinValue(float value)
{
    glUseProgram(_fenceProg);
    glUniform1f(_minLoc,value);
    glUseProgram(0);
    _glView->update();

}

void FenceProbeRenderer::SetMaxValue(float value)
{
    glUseProgram(_fenceProg);
    glUniform1f(_maxLoc,value);
    glUseProgram(0);
    _glView->update();

}


std::string FenceProbeRenderer::GetLabel() const
{
    return "Fence Volume Probe";
}

QWidget *FenceProbeRenderer::GetPanel(QWidget *parent)
{
    _panel = new FenceProbePanel(this,parent);
    return _panel;
}

std::string FenceProbeRenderer::GetDescription() const
{
    return "The Fence (or Plane) Probe is using cutting planes along the three "
            "primary axes (X,Y,Z) which sample from the data volume where the "
            "the two intersect.";
}

void FenceProbeRenderer::initGL(StateContext* cxt)
{
    struct Vert
    {
        GLfloat x,y,z;
        GLfloat i;
    };

    const float hExt=1.001f;
    Vert verts[] = {
      // x probe
        {0.f,-hExt,-hExt,0.f},
        {0.f, hExt,-hExt,0.f},
        {0.f, hExt, hExt,0.f},
        {0.f,-hExt, hExt,0.f},

        // y probe
        {-hExt,0.f,-hExt,hExt},
        { hExt,0.f,-hExt,hExt},
        { hExt,0.f, hExt,hExt},
        {-hExt,0.f, hExt,hExt},
     // z probe
        {-hExt,-hExt,0.f,2.f},
        { hExt,-hExt,0.f,2.f},
        { hExt, hExt,0.f,2.f},
        {-hExt, hExt,0.f,2.f}

    };

    GLuint inds[]={0,1, 2, 3, StateContext::END_INDEX,
                   4,5, 6, 7, StateContext::END_INDEX,
                   8,9,10,11, StateContext::END_INDEX};
    glGenVertexArrays(1,&_fenceVao);
    glGenBuffers(2,_fenceBuffs);

    glBindVertexArray(_fenceVao);
    glBindBuffer(GL_ARRAY_BUFFER,_fenceBuffs[0]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,_fenceBuffs[1]);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,4,GL_FLOAT,GL_FALSE,sizeof(Vert),0);

    glBufferData(GL_ARRAY_BUFFER,sizeof(verts),verts,GL_STATIC_DRAW);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(inds),inds,GL_STATIC_DRAW);
    glBindVertexArray(0);

    _fenceProg = cxt->sMgr.ProgForName("fence");
    if (!_fenceProg)
        _fenceProg = cxt->sMgr.LoadShaderProgram("fence","fence.vert","sample.frag");
    glUseProgram(_fenceProg);
    GLuint loc_vol = glGetUniformLocation(_fenceProg,"volData");
    glUniform1i(loc_vol,0);
    _mvpLoc = glGetUniformLocation(_fenceProg,"mvpMat");
    _xyzLocs[X_PROBE] = glGetUniformLocation(_fenceProg,"xOffset");
    _xyzLocs[Y_PROBE] = glGetUniformLocation(_fenceProg,"yOffset");
    _xyzLocs[Z_PROBE] = glGetUniformLocation(_fenceProg,"zOffset");
    _minLoc = glGetUniformLocation(_fenceProg,"minVal");
    _maxLoc = glGetUniformLocation(_fenceProg,"maxVal");
    _outlineLoc = glGetUniformLocation(_fenceProg,"isOutline");

    glUseProgram(0);

    BaseRenderer::initGL(cxt);
}


void FenceProbeRenderer::drawGL(StateContext *cxt)
{
    glEnable(GL_DEPTH_TEST);

    glBindVertexArray(_fenceVao);
    glUseProgram(_fenceProg);
    glUniformMatrix4fv(_mvpLoc,1,GL_FALSE,glm::value_ptr(cxt->mvpMat));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_3D,cxt->dataTexes[0]);
    glUniform1i(_outlineLoc,0);
    glDrawElements(GL_TRIANGLE_FAN,15,GL_UNSIGNED_INT,0);
    glUniform1i(_outlineLoc,1);
    glDrawElements(GL_LINE_LOOP,15,GL_UNSIGNED_INT,0);

    ASSERT_GL("FENCE DRAW");

    glDisable(GL_DEPTH_TEST);

}


void FenceProbeRenderer::cleanupGL(StateContext * /*cxt*/)
{
    glDeleteBuffers(2,_fenceBuffs);
    glDeleteVertexArrays(1,&_fenceVao);

}
