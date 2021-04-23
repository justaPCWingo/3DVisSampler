#include "GLIncludes.h"
#include "ExampleGLView.h"
#include "TemperatureSet.h"
#include "GLErrStream.h"
#include <QSurfaceFormat>
#include <QMouseEvent>
#include <fstream>

using namespace glm;


ExampleGLView::ExampleGLView(QWidget* parent, Qt::WindowFlags f)
    :QOpenGLWidget(parent,f)
    ,_mouseDown(false)
    ,_drawCage(true)
    ,_dragAnchor(0.)
    ,_activeRenderer(nullptr)
{
    QSurfaceFormat format;
    format.setVersion(4,3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setSwapBehavior(QSurfaceFormat::DoubleBuffer);

    setFormat(format);
}

void ExampleGLView::ResetPosition()
{
    //set default position
    _cxt.mdlMat = IDENTITY;
    _cxt.pos=vec3(0.);
    _cxt.viewMat = glm::lookAt(glm::vec3(0.),glm::vec3(0.),glm::vec3(0.,1.,0.));
    UpdateZStep(6);
}

bool ExampleGLView::drawCage() const
{
    return _drawCage;
}

void ExampleGLView::drawCage(const bool &d)
{
    if (d!=_drawCage)
    {
        _drawCage = d;
        update();
    }
}

bool ExampleGLView::useLerp() const
{
    //glBindTexture(GL_TEXTURE_3D,_cxt.dataTex);
    GLint mode=0;
    glBindTexture(GL_TEXTURE_3D,_cxt.dataTexes[0]);
    glGetTexParameterIiv(GL_TEXTURE_3D,GL_TEXTURE_MIN_FILTER,&mode);
    return GL_LINEAR==mode;
}

void ExampleGLView::useLerp(const bool &ul)
{
    GLint mode = ul ? GL_LINEAR : GL_NEAREST;
    for (int i=0; i<8; ++i)
    {
        glBindTexture(GL_TEXTURE_3D,_cxt.dataTexes[i]);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, mode);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, mode);
    }
}

void ExampleGLView::SetRenderer(BaseRenderer *rndr)
{
    if (rndr != _activeRenderer)
    {
        _activeRenderer = rndr;
        update();
    }

}


void ExampleGLView::initializeGL()
{
    // enable drivers
    glewExperimental=GL_TRUE;
    glewInit();

    glClearColor(.8f,.8f,1.f,1.f);

    const GLfloat hExt = 1.f;
    //const GLfloat subExt = hExt/2.;
    const GLuint END = StateContext::END_INDEX;
    GLfloat CUBE_verts[] =  {-hExt, hExt, hExt,  // 0
                             -hExt,-hExt, hExt,  // 1
                              hExt,-hExt, hExt,  // 2
                              hExt, hExt, hExt,  // 3
                             -hExt, hExt,-hExt,  // 4
                              hExt, hExt,-hExt,  // 5
                              hExt,-hExt,-hExt,  // 6
                             -hExt,-hExt,-hExt, // 7
                            };

    GLfloat CUBE_tCoords[] ={0.f, 1.f, 1.f,  // 0
                             0.f, 0.f, 1.f,  // 1
                             1.f, 0.f, 1.f,  // 2
                             1.f, 1.f, 1.f,  // 3
                             0.f, 1.f, 0.f,  // 4
                             1.f, 1.f, 0.f,  // 5
                             1.f, 0.f, 0.f,  // 6
                             0.f, 0.f, 0.f,  // 7
                            };

    GLuint CUBE_faces[] = {0,1,2,3,END,
                           3,2,6,5,END,
                           5,6,7,4,END,
                           4,7,1,0,END,
                           1,7,6,2,END,
                           4,0,3,5,END,
                          };
    GLuint CAGE_lines[] = { 0,1,   1,2,   2,3,   3,0,
                            4,5,   5,6,   6,7,   7,4,
                            0,4,   1,7,   2,6,   3,5
                            };
//    glEnable(GL_DEBUG_OUTPUT);
//    glDebugMessageCallback(dbgCallback,nullptr);
//    glEnable(GL_DEPTH_TEST);
//    glEnable(GL_CULL_FACE);
//    glCullFace(GL_BACK);
    glEnable(GL_PRIMITIVE_RESTART);
    glPrimitiveRestartIndex(StateContext::END_INDEX);

    glGenVertexArrays(VAO_COUNT,_cxt.vao);
    glGenBuffers(BUFF_COUNT,_cxt.buffs);

    //Cube Vertex Array
    glBindVertexArray(_cxt.vao[CUBE_VAO]);
    glBindBuffer(GL_ARRAY_BUFFER,_cxt.buffs[CUBE_VERT_BUFF]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,_cxt.buffs[CUBE_FACE_BUFF]);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,0,0);
    glBufferData(GL_ARRAY_BUFFER,sizeof(CUBE_verts),CUBE_verts,GL_STATIC_DRAW);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(CUBE_faces),CUBE_faces,GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER,_cxt.buffs[CUBE_TCOORD_BUFF]);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,0,0);
    glBufferData(GL_ARRAY_BUFFER,sizeof(CUBE_tCoords),CUBE_tCoords,GL_STATIC_DRAW);

    //Cage Vertex Array
    glBindVertexArray(_cxt.vao[CAGE_VAO]);
    glBindBuffer(GL_ARRAY_BUFFER,_cxt.buffs[CUBE_VERT_BUFF]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,_cxt.buffs[CUBE_CAGE_BUFF]);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,0,0);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(CAGE_lines),CAGE_lines,GL_STATIC_DRAW);

    //message test
    //const char dbgMsg[]= "Test Debug message";
    //glDebugMessageInsert(GL_DEBUG_SOURCE_APPLICATION,GL_DEBUG_TYPE_OTHER,1,GL_DEBUG_SEVERITY_NOTIFICATION,strlen(dbgMsg),dbgMsg);

    glBindVertexArray(0);

    _cxt.sMgr.SetRelativeDirectory("./shaders/");
    _cxt.fillProg = _cxt.sMgr.LoadShaderProgramSet("fill");
    _cxt.fMvpLoc = _cxt.sMgr.GetUniformLocation(_cxt.fillProg,"mvpMat");
    _cxt.fColorLoc = _cxt.sMgr.GetUniformLocation(_cxt.fillProg,"fillColor");

    std::fstream inFile("dummyData.txt");
    if (!inFile.good())
    {
        std::cerr<<"Infile not found"<<std::endl;
        exit(1);
    }
    TemperatureSet data=TemperatureSet(inFile);
    inFile.close();

    const unsigned int NDIM = 128;
    data.SetCubeDim(NDIM);

#if not (defined(USE_TEX_CHUNKING) || defined(USE_BUFF_CHUNKING))
    _cxt.dataTexes[0] = LoadSampleSet(data);
#else
    glm::ivec3 bisectFoci =glm::ivec3(64,64,64);
    Octifier octer(&data,bisectFoci,true);
    //normalized offset
    _cxt.dataThresholds = static_cast<glm::vec3>(bisectFoci) / static_cast<float>(NDIM);

#ifdef USE_TEX_CHUNKING
    _cxt.dataTexes = SampleOctetToTex(octer,GL_TEXTURE0);
#else
    _cxt.dataValues=SampleOctetToVals(octer);
    _cxt.texMaxdims = octer.maxBuffSize();
    glGenTextures(1,&_cxt.dataTexes[0]);
    glBindTexture(GL_TEXTURE_3D,_cxt.dataTexes[0]);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glActiveTexture(GL_TEXTURE0);
    glTexImage3D(GL_TEXTURE_3D,0,GL_RED,_cxt.texMaxdims.x,_cxt.texMaxdims.y,_cxt.texMaxdims.z,0,GL_RED,GL_FLOAT,nullptr);

#endif
#endif

    ResetPosition();

    if(_activeRenderer)
        _activeRenderer->initGL(&_cxt);
}


void ExampleGLView::resizeGL(int w, int h)
{
    _cxt.projMat = glm::perspective(100.f,static_cast<float>(w)/static_cast<float>(h),0.001f,1000.0f);
    _cxt.pxWidth = static_cast<GLuint>(w);
    _cxt.pxHeight = static_cast<GLuint>(h);
    if(_activeRenderer && _activeRenderer->initialized())
        _activeRenderer->resizeGL(&_cxt);
}

void ExampleGLView::paintGL()
{
    _cxt.UpdateMVP();
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

    if (_drawCage)
        DrawCage();
    if (_activeRenderer)
    {
        if (!_activeRenderer->initialized())
            _activeRenderer->initGL(&_cxt);
        _activeRenderer->drawGL(&_cxt);
    }

}


void ExampleGLView::closeEvent(QCloseEvent *event)
{
    //Add cleanup here
    for(size_t i=0; i<_cxt.dataValues.size();++i)
    {
        delete[] _cxt.dataValues[i];
        _cxt.dataValues[i]=nullptr;
    }
    glDeleteBuffers(BUFF_COUNT,_cxt.buffs);
    glDeleteVertexArrays(VAO_COUNT,_cxt.vao);
    glDeleteTextures(_cxt.dataTexes.size(),_cxt.dataTexes.data());
    _cxt.sMgr.DeleteAllPrograms();

    QOpenGLWidget::closeEvent(event);
}

void ExampleGLView::DrawCage()
{
    glEnable(GL_DEPTH_TEST);
    //draw cage
    glBindVertexArray(_cxt.vao[CAGE_VAO]);

    glUseProgram(_cxt.fillProg);
    glUniformMatrix4fv(_cxt.fMvpLoc,1,GL_FALSE,glm::value_ptr(_cxt.mvpMat));
    glUniform4fv(_cxt.fColorLoc,1,glm::value_ptr(glm::vec4(1.,1.,1.,1.)));

    glDrawElements(GL_LINES,24,GL_UNSIGNED_INT,0);
    glBindVertexArray(0);
    glDisable(GL_DEPTH_TEST);
}


void ExampleGLView::UpdateXStep(const float & step)
{
    UpdateStep(vec3(step,0.,0.));
}

void ExampleGLView::UpdateYStep(const float & step)
{
    UpdateStep(vec3(0.,step,0.));
}


void ExampleGLView::UpdateZStep(const float & step)
{
    UpdateStep(vec3(0.,0.,step));
}

void ExampleGLView::UpdateStep(const vec3 & step)
{
    _cxt.pos+=step;
    glm::vec3 center=_cxt.pos;
    center[2]-=1.f;
    _cxt.viewMat=glm::lookAt(_cxt.pos, //eye
                            center, //center
                            glm::vec3(0.,1.,0.)  //up
                            );

}

void ExampleGLView::RelativeMdlRot(const glm::quat & axis)
{
    //rotate relative to mdlMat orientation
    _cxt.mdlMat = _cxt.mdlMat*glm::mat4_cast(axis);
}

void ExampleGLView::CameraMdlRot(const glm::quat & axis)
{
    //rotate relative to camera view
    glm::quat mdlQuat = glm::quat_cast(_cxt.mdlMat);
    glm::quat invMdlQuat = glm::conjugate(mdlQuat);
    _cxt.mdlMat = _cxt.mdlMat*glm::mat4_cast(invMdlQuat*axis*mdlQuat);
}

void ExampleGLView::UpdateXRot(float deg)
{
    float rad = glm::radians(fmod(deg,360.f));
    glm::quat rot(cosf(rad),0.f,sinf(rad),0.f);
    CameraMdlRot(rot);
}

void ExampleGLView::UpdateYRot(float deg)
{
    float rad = glm::radians(fmod(deg,360.f));
    glm::quat rot(cosf(rad),sinf(rad),0.f,0.f);
    CameraMdlRot(rot);
}

void ExampleGLView::UpdateZRot(float deg)
{
    float rad = glm::radians(fmod(deg,360.f));
    glm::quat rot(cosf(rad),0.f,0.f,sinf(rad));
    CameraMdlRot(rot);
}


void ExampleGLView::mousePressEvent(QMouseEvent *event)
{
    _mouseDown=true;
    _dragAnchor=vec2(event->x(),event->y());
    event->accept();
}

void ExampleGLView::mouseReleaseEvent(QMouseEvent * /*event*/)
{
}

void ExampleGLView::mouseMoveEvent(QMouseEvent *event)
{

    if(_mouseDown && (_dragAnchor.x!=event->x() || _dragAnchor.y!=event->y()))
    {
        vec4 start = vec4(_dragAnchor,0.,1.);
        vec4 finish = vec4(event->x(),event->y(),0.,1.);

        if (event->buttons() & Qt::LeftButton)
        {
            vec2 delta = (start - finish)/2.f;
            UpdateXRot(delta.x);
            UpdateYRot(delta.y);
            update();
        }
        else if (event->buttons() & Qt::RightButton)
        {
            //from pixel view to display face
            QRect r = this->rect();
            start.x = ((2*(start.x/r.width())) - 1);
            start.y = -((2*(start.y/r.height())) - 1);
            finish.x = ((2*(finish.x/r.width())) - 1);
            finish.y = -((2*(finish.y/r.height())) - 1);

            UpdateStep(finish-start);
            update();

        }
        _dragAnchor=vec2(event->x(),event->y());
        event->accept();
    }
}

void ExampleGLView::wheelEvent(QWheelEvent *event)
{
    float angle = event->angleDelta().y();

    float stepSize = 0.01f;
    if (event->modifiers() & Qt::ShiftModifier)
        stepSize*=.1f;
    UpdateZStep(angle*stepSize);
    update();
    event->accept();
}

GLuint ExampleGLView::LoadSampleSet(SampleSet & samples)
{
    GLfloat* buff = samples.GenerateData(true);
    unsigned int cubedim = samples.GetCubeDim();

    //glUseProgram(_cxt.dataProg);
    //glUniform2fv(cxt.dRngLoc,1,glm::value_ptr(samples.GetValueRange()));
    //glUniform1i(_cxt.dvolLoc,0);

    GLuint ret=0;
    glGenTextures(1,&ret);
    glBindTexture(GL_TEXTURE_3D,ret);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glActiveTexture(GL_TEXTURE0);
    glTexImage3D(GL_TEXTURE_3D,0,GL_RED,cubedim,cubedim,cubedim,0,GL_RED,GL_FLOAT,buff);

    delete[] buff;
    return ret;

}

std::vector<GLuint> ExampleGLView::SampleOctetToTex(Octifier & sampleGen,GLuint baseTexture)
{
    std::vector<GLuint> tIds(8,0);

    glGenTextures(tIds.size(),tIds.data());
    glm::ivec3 counts;
    for(GLuint i =0; i<tIds.size();++i)
    {
        glBindTexture(GL_TEXTURE_3D,tIds[i]);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        //glActiveTexture(baseTexture+i);
        float* buff = sampleGen(&counts);
        glTexImage3D(GL_TEXTURE_3D,0,GL_RED,counts.x,counts.y,counts.z,0,GL_RED,GL_FLOAT,buff);
        delete[] buff;

        ASSERT_GL("TEX ISSUES");
    }

    return tIds;
}

std::vector<float *> ExampleGLView::SampleOctetToVals(Octifier &sampleGen)
{
    std::vector<float*> buffs(8,nullptr);

    for(size_t i=0;i<buffs.size();++i)
    {
        buffs[i] = sampleGen();
    }
    return buffs;
}
