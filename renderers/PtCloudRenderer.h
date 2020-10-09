#pragma once

#include "BaseRenderer.h"

class PtCloudPanel;

class PtCloudRenderer : public BaseRenderer
{
public:
    PtCloudRenderer();

    std::string GetLabel() const override;
    QWidget *GetPanel(QWidget* parent) override;

    void initGL(StateContext *cxt) override;
    void drawGL(StateContext *cxt) override;
    void cleanupGL(StateContext *cxt) override;

private:

    PtCloudPanel* _panel;

};

