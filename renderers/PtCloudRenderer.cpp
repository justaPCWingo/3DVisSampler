#include "PtCloudRenderer.h"
#include "PtCloudPanel.h"
#include "../ExampleGLView.h"
#include "../GLErrStream.h"

PtCloudRenderer::PtCloudRenderer(ExampleGLView* glView)
    :BaseRenderer(glView)
    ,_panel(nullptr)
    ,_ptSampleCount(0)
    ,_ptVao(0)
    ,_ptBuff(0)
    ,_ptSampleProg(0)
    ,_mvpLoc(-1)
    ,_minLoc(-1)
    ,_maxLoc(-1)
    ,_jitterLoc(-1)
{

}


QWidget *PtCloudRenderer::GetPanel(QWidget* parent)
{
    _panel = new PtCloudPanel(this,parent);
    return _panel;
}

std::string PtCloudRenderer::GetDescription() const
{
    return "A Point Cloud samples the data volume either at regular "
           "intervals, which will produce the \"Cornrow Effect\"; "
            "jittering (offsetting each point by small random offsets) "
            "can alleviate this artifact while maintaining proper sampling.";
}

void PtCloudRenderer::initGL(StateContext* cxt)
{
    unsigned int ptExt = 80;
    _ptSampleCount = pow(ptExt,3);
    glGenVertexArrays(1,&_ptVao);
    glGenBuffers(1,&_ptBuff);
    GeneratePts(cxt,1.,ptExt);

    _ptSampleProg = cxt->sMgr.ProgForName("dataSample");
    if (!_ptSampleProg)
        _ptSampleProg = cxt->sMgr.LoadShaderProgram("dataSample","fill.vert","sample.frag");
    glUseProgram(_ptSampleProg);
    GLuint loc_vol = glGetUniformLocation(_ptSampleProg,"volData");
    glUniform1i(loc_vol,0);
    _mvpLoc = glGetUniformLocation(_ptSampleProg,"mvpMat");
    _minLoc = glGetUniformLocation(_ptSampleProg,"minVal");
    _maxLoc = glGetUniformLocation(_ptSampleProg,"maxVal");
    _jitterLoc = glGetUniformLocation(_ptSampleProg,"jitter");
    _lbbLoc = glGetUniformLocation(_ptSampleProg,"leftBottomBack");
    _rtfLoc = glGetUniformLocation(_ptSampleProg,"rightTopFront");
    glUseProgram(0);

    BaseRenderer::initGL(cxt);
}

void PtCloudRenderer::drawGL(StateContext *cxt)
{
    glEnable(GL_DEPTH_TEST);

    glBindVertexArray(_ptVao);
    glUseProgram(_ptSampleProg);
    glUniformMatrix4fv(_mvpLoc,1,GL_FALSE,glm::value_ptr(cxt->mvpMat));

    //glUniform1i(glGetUniformLocation(cxt.fillProg,"flatColor"),0);

#if not (defined(USE_TEX_CHUNKING) || defined(USE_BUFF_CHUNKING))
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_3D,cxt->dataTexes[0]);
    glDrawArrays(GL_POINTS,0,_ptSampleCount);
#else

#ifdef USE_BUFF_CHUNKING
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_3D,cxt->dataTexes[0]);
#endif

    glm::vec3 minMaxes[]= {
                            {0.,0.,0.},{.5,.5,.5},
                            {.5,0.,0.},{1.,.5,.5},
                            {0.,.5,0.},{.5,1.,.5},
                            {.5,.5,0.},{1.,1.,.5},
                            {0.,0.,.5},{.5,.5,1.},
                            {.5,0.,.5},{1.,.5,1.},
                            {0.,.5,.5},{.5,1.,1.},
                            {.5,.5,.5},{1.,1.,1.},
                          };

    for(int i=0;i<8;++i)
    {
        glm::vec3 & mins=minMaxes[i*2];
        glm::vec3 & maxes=minMaxes[(i*2)+1];
        glUniform3fv(_lbbLoc,1,glm::value_ptr(mins));
        glUniform3fv(_rtfLoc,1,glm::value_ptr(maxes));

#ifdef USE_TEX_CHUNKING
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_3D,cxt->dataTexes[i]);
#else
        glTexSubImage3D(GL_TEXTURE0,0,0,0,0,cxt->texMaxdims.x,cxt->texMaxdims.y,cxt->texMaxdims.z,GL_RED,GL_FLOAT,cxt->dataValues[i]);
#endif
        glDrawArrays(GL_POINTS,0,_ptSampleCount);
    }
    glUniform3f(_lbbLoc,0.,0.,0.);
    glUniform3f(_rtfLoc,1.,1.,1.);
#endif

    glDisable(GL_DEPTH_TEST);
}

void PtCloudRenderer::cleanupGL(StateContext * /*cxt*/)
{
    glDeleteBuffers(1,&_ptBuff);
    glDeleteVertexArrays(1,&_ptVao);
}

void PtCloudRenderer::SetMinValue(float value)
{
    glUseProgram(_ptSampleProg);
    glUniform1f(_minLoc,value);
    glUseProgram(0);
    _glView->update();
}

void PtCloudRenderer::SetMaxValue(float value)
{
    glUseProgram(_ptSampleProg);
    glUniform1f(_maxLoc,value);
    glUseProgram(0);
    _glView->update();
}

void PtCloudRenderer::UseJitter(bool use)
{
    glUseProgram(_ptSampleProg);
    glUniform1i(_jitterLoc,use);
    glUseProgram(0);
    _glView->update();

}


std::string PtCloudRenderer::GetLabel() const
{
    return "Point Cloud";
}

void PtCloudRenderer::GeneratePts(StateContext * /*cxt*/,const float & hExt,const unsigned int & steps)
{
    float coordStep = (hExt*2)/(steps-1.0);
    float texStep = 1/(steps-1.);

    struct LocPt
    {
        float x,y,z,s,t,u;
    };

    unsigned int storageSize = pow(steps,3)*sizeof(LocPt);
    LocPt* pts = new LocPt[storageSize];

    for(unsigned int x = 0; x<steps;++x)
    {
        for(unsigned int y=0;y<steps;++y)
        {
            for(unsigned int z=0;z<steps;++z)
            {
                unsigned int i = (x*pow(steps,2))+(y*steps)+z;
                LocPt & pt = pts[i];
                pt.x = x*coordStep - hExt;
                pt.y = y*coordStep - hExt;
                pt.z = z*coordStep - hExt;

                pt.s = x*texStep;
                pt.t = y*texStep;
                pt.u = z*texStep;
            }
        }
    }

    glBindVertexArray(_ptVao);
    glBindBuffer(GL_ARRAY_BUFFER,_ptBuff);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(LocPt),0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(LocPt),(void*)(sizeof(float)*3));
    glBufferData(GL_ARRAY_BUFFER,sizeof(LocPt)*storageSize,reinterpret_cast<float*>(pts),GL_STATIC_DRAW);
    glBindVertexArray(0);

    delete[] pts;
}
