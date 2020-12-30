#include "VolSliceRenderer.h"
#include "../ExampleGLView.h"

const unsigned int VolSliceRenderer::MAX_PLANE_COUNT = 1000;
const float VolSliceRenderer::DIAGONAL_HEXT = sqrt(3.f);

VolSliceRenderer::VolSliceRenderer(ExampleGLView *glView)
    :VolumeRenderer(glView)
    ,_planeCount(1000)
    ,_vao(0)
    ,_buff(0)
    ,_vUpLoc(-1)
    ,_vRightLoc(-1)
    ,_vpLoc(-1)
    ,_rotMatLoc(-1)
{

}

unsigned int VolSliceRenderer::planeCount() const
{
    return _planeCount;
}

void VolSliceRenderer::planeCount(const unsigned int &pc)
{
    if (pc!=_planeCount)
    {
        RegenerateSlices();
    }
}

std::string VolSliceRenderer::GetLabel() const
{
    return "Slice Volume Rendering";
}

std::string VolSliceRenderer::GetDescription() const
{
    return "Direct Volume Rendering (DVR) is any method of rendering that targets a volume "
            "instead of a surface. This approach uses a series of planes facing the camera, "
            "rendered from back to front, which samples the volume with each pass. The more "
            "planes, the finer the sampling detail. Each plane is two triangles, and a GPU can "
            "render millions of triangles in the blink of an eye, so the detail can be quite fine."
            "\n\n**NOTE:** Sample Count widget does not work correctly for this example; will be fixed in the future";
}

void VolSliceRenderer::initGL(StateContext *cxt)
{
    _dvrProg = cxt->sMgr.ProgForName("sliceDVR");
    if (!_dvrProg)
        _dvrProg = cxt->sMgr.LoadShaderProgramSet("sliceDVR");
    LoadShaderLocations();

    _vUpLoc=glGetUniformLocation(_dvrProg,"vUp");
    _vRightLoc=glGetUniformLocation(_dvrProg,"vRight");
    _vpLoc = glGetUniformLocation(_dvrProg,"vpMat");
    _rotMatLoc=glGetUniformLocation(_dvrProg,"invRotMat");

    glGenVertexArrays(1,&_vao);
    glGenBuffers(1,&_buff);

    glBindVertexArray(_vao);
    glBindBuffer(GL_ARRAY_BUFFER,_buff);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(LocVert),0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(LocVert),(void*)(sizeof(float)*3));
    glBufferData(GL_ARRAY_BUFFER,sizeof(LocVert)*MAX_PLANE_COUNT*6,0,GL_DYNAMIC_DRAW);
    RegenerateSlices();
    BaseRenderer::initGL(cxt);

#ifdef USE_DATA_CHUNKING
    for(GLuint i=0;i<cxt->dataTexes.size();++i)
    {
        glActiveTexture(GL_TEXTURE0+i);
        glBindTexture(GL_TEXTURE0+i,cxt->dataTexes[i]);
    }
#endif
}

void VolSliceRenderer::SetSampleSteps(unsigned int stepCount)
{
    if(_planeCount!=stepCount)
    {
        _planeCount = stepCount;
        glBindVertexArray(_vao);
        RegenerateSlices();
        glBindVertexArray(0);
        _glView->update();
    }
}

void VolSliceRenderer::drawGL(StateContext *cxt)
{
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_BLEND);

    // Set depth mask as read-only so cage is properly overlain, but rendering still works
    // since this method requires rendering planes back-to-front
    // If need be, we can manually fill in depth values based on final depth value, without
    // using depth for self-rendering.

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);

    glm::mat4 rotMat = glm::inverse(cxt->mdlMat);
    //Remove potential translations, keeping scaling and rotating
    rotMat[3]=glm::vec4(0.,0.,0.,1.);
    glm::mat4 vpMat = cxt->projMat * cxt->viewMat;

    glm::vec3 vRight(cxt->viewMat[0][0],cxt->viewMat[1][0],cxt->viewMat[2][0]);
    glm::vec3 vUp(cxt->viewMat[0][1],cxt->viewMat[1][1],cxt->viewMat[2][1]);

    glBindVertexArray(_vao);
    glUseProgram(_dvrProg);
    glUniform3fv(_threshLoc,1,glm::value_ptr(cxt->dataThresholds));
    glUniformMatrix4fv(_mvpLoc,1,GL_FALSE,glm::value_ptr(cxt->mvpMat));
    glUniformMatrix4fv(_vpLoc,1,GL_FALSE,glm::value_ptr(vpMat));
    glUniformMatrix4fv(_rotMatLoc,1,GL_FALSE,glm::value_ptr(rotMat));

    glUniform3fv(_vUpLoc,1,glm::value_ptr(vUp));
    glUniform3fv(_vRightLoc,1,glm::value_ptr(vRight));


    glDrawArrays(GL_TRIANGLES,0,_planeCount*6);

    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glDisable(GL_DEPTH_TEST);
}

void VolSliceRenderer::RegenerateSlices()
{


    LocVert buff[MAX_PLANE_COUNT*6];

    const float stepsize = (DIAGONAL_HEXT*2.f) / (_planeCount-1);

    unsigned index=0;
    float  offs;
    //for(offs = DIAGONAL_HEXT; offs >= -DIAGONAL_HEXT; offs-=stepsize)
    for(offs = -DIAGONAL_HEXT; offs <= DIAGONAL_HEXT; offs+=stepsize)
    {
        BuildSlice(&buff[index],offs);
        index+=6;
    }

    glBufferSubData(GL_ARRAY_BUFFER,0,sizeof(LocVert)*_planeCount*6,buff);
}

void VolSliceRenderer::BuildSlice(LocVert buff[], const float &z)
{
    static const float MIN_STU = 1.f - DIAGONAL_HEXT;
    const float texU = (z+DIAGONAL_HEXT/(2.f*DIAGONAL_HEXT))*DIAGONAL_HEXT - MIN_STU;

    buff[0]={-DIAGONAL_HEXT, DIAGONAL_HEXT,z, MIN_STU,       DIAGONAL_HEXT,texU};
    buff[1]={-DIAGONAL_HEXT,-DIAGONAL_HEXT,z, MIN_STU,       MIN_STU,      texU};
    buff[2]={ DIAGONAL_HEXT,-DIAGONAL_HEXT,z, DIAGONAL_HEXT, MIN_STU,      texU};

    buff[3]={-DIAGONAL_HEXT, DIAGONAL_HEXT,z, MIN_STU,       DIAGONAL_HEXT,texU};
    buff[4]={ DIAGONAL_HEXT,-DIAGONAL_HEXT,z, DIAGONAL_HEXT, MIN_STU,      texU};
    buff[5]={ DIAGONAL_HEXT, DIAGONAL_HEXT,z, DIAGONAL_HEXT, DIAGONAL_HEXT,texU};
}


