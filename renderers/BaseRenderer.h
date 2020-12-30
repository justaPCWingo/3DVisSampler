#pragma once
#include "GLIncludes.h"
#include<QWidget>
#include "Context.h"
#include <string>

class ExampleGLView;

class BaseRenderer
{
public:
    BaseRenderer(ExampleGLView* glView);

    virtual ~BaseRenderer() {};

    virtual std::string GetLabel() const=0;
    virtual std::string GetDescription() const=0;
    virtual QWidget* GetPanel(QWidget* parent)=0;

    virtual void initGL(StateContext * /*cxt*/) {_initialized=true;};
    virtual void drawGL(StateContext * cxt)=0;
    virtual void cleanupGL(StateContext * /*cxt*/) {};

    virtual void resizeGL(StateContext * /*cxt*/) {};

    bool initialized() const;

protected:
    bool _initialized;
    ExampleGLView* _glView;
};

