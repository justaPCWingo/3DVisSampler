#pragma once
#include "GLIncludes.h"
#include "ShaderMgr.h"
#include <vector>
#include <iostream>
#include <iomanip>

enum {
    CAGE_VAO=0,
    CUBE_VAO,

    VAO_COUNT
};

enum {
    CUBE_VERT_BUFF=0,
    CUBE_TCOORD_BUFF,
    CUBE_FACE_BUFF,
    CUBE_CAGE_BUFF,

    BUFF_COUNT
};

const glm::mat4 IDENTITY=glm::mat4(1.0,0.0,0.0,0.0,
                              0.0,1.0,0.0,0.0,
                              0.0,0.0,1.0,0.0,
                              0.0,0.0,0.0,1.0);
struct StateContext
{
    static const GLuint END_INDEX=999999;

    GLuint vao[VAO_COUNT]={0};
    GLuint buffs[BUFF_COUNT]={0};
    //GLuint dataTex=0;
    std::vector<GLuint> dataTexes = std::vector<GLuint>(8,0);
    std::vector<GLfloat*> dataValues = std::vector<GLfloat*>(8,nullptr);
    glm::vec3 dataThresholds = glm::vec3(1.);
    glm::ivec3 texMaxdims = glm::ivec3(0);

    glm::mat4 projMat = IDENTITY;
    glm::mat4 viewMat= IDENTITY;
    glm::mat4 mdlMat = IDENTITY;
    glm::mat4 mvpMat = IDENTITY;


    bool useOrtho = false;
    unsigned int  drawMode = false;

    glm::vec3 pos = glm::vec3(0.,0.,4.);

    ShaderMgr sMgr=ShaderMgr();

    GLuint fillProg = 0;
    GLuint fMvpLoc = 0;
    GLuint fColorLoc = 0;
    GLuint pxWidth=0;
    GLuint pxHeight=0;

    void UpdateMVP() {mvpMat = projMat * viewMat * mdlMat;}
};


///////

std::ostream & operator<<(std::ostream & out, glm::mat4 & inMat);
std::ostream & operator<<(std::ostream & out, glm::vec4 & inMat);
std::ostream & operator<<(std::ostream & out, glm::vec3 & inMat);
