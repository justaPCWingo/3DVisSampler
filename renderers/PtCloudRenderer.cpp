#include "PtCloudRenderer.h"
#include "PtCloudPanel.h"

PtCloudRenderer::PtCloudRenderer()
    :BaseRenderer(0)
    ,_panel(nullptr)
{

}


QWidget *PtCloudRenderer::GetPanel(QWidget* parent)
{
    _panel = new PtCloudPanel(parent);
    return _panel;
}

void PtCloudRenderer::initGL(StateContext* cxt)
{
//    unsigned int ptExt = 80;
//    cxt.ptSampleCount = pow(ptExt,3);
//    GeneratePts(cxt,hExt,ptExt);

}

void PtCloudRenderer::drawGL(StateContext *cxt)
{

}

void PtCloudRenderer::cleanupGL(StateContext *cxt)
{

}


std::string PtCloudRenderer::GetLabel() const
{
    return "Point Cloud";
}
