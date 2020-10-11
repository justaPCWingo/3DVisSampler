#include "FenceProbePanel.h"
#include "ui_FenceProbePanel.h"
#include "FenceProbeRenderer.h"

FenceProbePanel::FenceProbePanel(FenceProbeRenderer* rndr,QWidget *parent)
    :QWidget(parent)
    ,_ui(new Ui::FenceProbePanel)
    ,_renderer(rndr)
{
    _ui->setupUi(this);
}

FenceProbePanel::~FenceProbePanel()
{
    delete _ui;
}

void FenceProbePanel::probeSlider_valueChanged(int value,int probeInd,QSlider* slider)
{
    // to [-1,1]
    float minVal=static_cast<float>(slider->minimum());
    float fVal = 2.f*((value-minVal)/(slider->maximum())) - 1.;
    _renderer->updateProbePosition(-fVal,probeInd);

}

void FenceProbePanel::on_xProbeSlider_valueChanged(int value)
{
    probeSlider_valueChanged(value,X_PROBE,_ui->xProbeSlider);
}

void FenceProbePanel::on_yProbeSlider_valueChanged(int value)
{
    probeSlider_valueChanged(value,Y_PROBE,_ui->yProbeSlider);
}

void FenceProbePanel::on_zProbeSlider_valueChanged(int value)
{
    probeSlider_valueChanged(value,Z_PROBE,_ui->zProbeSlider);
}

void FenceProbePanel::on_minSlider_valueChanged(int value)
{
    float newMin = static_cast<float>(value)/_ui->minSlider->maximum();
    _renderer->SetMinValue(newMin);
}

void FenceProbePanel::on_maxSlider_valueChanged(int value)
{
    float newMax = static_cast<float>(value)/_ui->maxSlider->maximum();
    _renderer->SetMaxValue(newMax);
}
