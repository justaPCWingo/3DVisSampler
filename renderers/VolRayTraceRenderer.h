#pragma once

#include "BaseRenderer.h"

class VolRayTraceRenderer : public BaseRenderer
{
public:
    VolRayTraceRenderer();

    // BaseRenderer interface
public:
    std::string GetLabel() const override;
    QWidget *GetPanel(QWidget *parent) override;
    void initGL(StateContext *cxt) override;
    void drawGL(StateContext *cxt) override;
    void cleanupGL(StateContext *cxt) override;
};

