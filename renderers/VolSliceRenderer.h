#pragma once

#include "VolumeRenderer.h"

class VolSliceRenderer : public VolumeRenderer
{
public:
    VolSliceRenderer(ExampleGLView* glView);

    unsigned int planeCount() const;
    void planeCount(const unsigned int &pc);

    std::string GetLabel() const override;
    std::string GetDescription() const override;
    void initGL(StateContext *cxt) override;
    void drawGL(StateContext *cxt) override;

    //void SetSampleSteps(unsigned int stepCount) override;

private:

    struct LocVert
    {
        float x,y,z,s,t,u;
    };

    static const unsigned int MAX_PLANE_COUNT;
    static const float DIAGONAL_HEXT;

    void RegenerateSlices();
    void BuildSlice(LocVert buff[],const float & z);

    unsigned int _planeCount;
    GLuint _vao;
    GLuint _buff;
    GLuint _vUpLoc;
    GLuint _vRightLoc;
    GLuint _vpLoc;
    GLuint _rotMatLoc;
};

