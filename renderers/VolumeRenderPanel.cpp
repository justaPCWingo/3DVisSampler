#include "VolumeRenderPanel.h"
#include "ui_VolumeRenderPanel.h"
#include "VolRayTraceRenderer.h"

VolumeRenderPanel::VolumeRenderPanel(VolRayTraceRenderer* rndr,QWidget *parent)
    :QWidget(parent)
    ,_ui(new Ui::VolumeRenderPanel)
    ,_renderer(rndr)
{
    _ui->setupUi(this);
    _ui->rangeLbl->setText(QString("Range: [")+
                           QString::number(_ui->sampleSpinner->minimum())+
                           ","+
                           QString::number(_ui->sampleSpinner->maximum())
                           +"]");
}

VolumeRenderPanel::~VolumeRenderPanel()
{
    delete _ui;
}

void VolumeRenderPanel::on_minSlider_valueChanged(int value)
{
    float newMin = static_cast<float>(value)/_ui->minSlider->maximum();
    _renderer->SetMinValue(newMin);
}

void VolumeRenderPanel::on_maxSlider_valueChanged(int value)
{
    float newMax = static_cast<float>(value)/_ui->maxSlider->maximum();
    _renderer->SetMaxValue(newMax);
}

void VolumeRenderPanel::on_sampleSpinner_valueChanged(int arg1)
{
    _renderer->SetSampleSteps(static_cast<unsigned int>(arg1));
}

void VolumeRenderPanel::on_opacSlider_valueChanged(int value)
{
    float newOpac = pow(static_cast<float>(value)/_ui->opacSlider->maximum(),3);
    _renderer->SetOpacity(newOpac);
}

void VolumeRenderPanel::on_opacCB_toggled(bool checked)
{
    _renderer->SetUseOmitOpacity(checked);
}
