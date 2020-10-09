#pragma once
#include "GLIncludes.h"
#include<QWidget>
#include "Context.h"
#include <string>

class BaseRenderer
{
public:
    BaseRenderer(StateContext* cxt);

    virtual ~BaseRenderer() {};

    virtual std::string GetLabel() const=0;
    virtual QWidget* GetPanel(QWidget* parent)=0;

    virtual void initGL(StateContext *cxt) {};
    virtual void drawGL(StateContext *cxt)=0;
    virtual void cleanupGL(StateContext *cxt) {};

protected:
    StateContext* _cxt;
};

