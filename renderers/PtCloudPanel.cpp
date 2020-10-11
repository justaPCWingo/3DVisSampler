#include "PtCloudPanel.h"
#include "ui_PtCloudPanel.h"
#include "PtCloudRenderer.h"

PtCloudPanel::PtCloudPanel(PtCloudRenderer* rndr,QWidget *parent)
    :QWidget(parent)
    ,_ui(new Ui::PtCloudPanel)
    ,_renderer(rndr)
{
    _ui->setupUi(this);
}

PtCloudPanel::~PtCloudPanel()
{
    delete _ui;
}

void PtCloudPanel::on_minSlider_valueChanged(int value)
{
    float newMin = static_cast<float>(value)/_ui->minSlider->maximum();
    _renderer->SetMinValue(newMin);
}

void PtCloudPanel::on_maxSlider_valueChanged(int value)
{
    float newMax = static_cast<float>(value)/_ui->maxSlider->maximum();
    _renderer->SetMaxValue(newMax);

}

void PtCloudPanel::on_jitterCB_toggled(bool checked)
{
    _renderer->UseJitter(checked);
}
