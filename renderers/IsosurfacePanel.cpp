#include "IsosurfacePanel.h"
#include "ui_IsosurfacePanel.h"
#include "IsosurfaceRenderer.h"

IsosurfacePanel::IsosurfacePanel(IsosurfaceRenderer *rndr, QWidget *parent) :
    QWidget(parent),
    _ui(new Ui::IsosurfacePanel),
    _renderer(rndr)
{
    _ui->setupUi(this);
}

IsosurfacePanel::~IsosurfacePanel()
{
    delete _ui;
}

void IsosurfacePanel::on_shadingCB_stateChanged(int state)
{
    _renderer->setUseShading(state==Qt::Checked);

}

void IsosurfacePanel::on_valSlider_sliderMoved(int position)
{
    QSlider* pSender=dynamic_cast<QSlider*>(this->sender());
    float frac = (1.f*position)/(pSender->maximum()-pSender->minimum());
    std::cout<<"VAL: "<<frac<<std::endl;
    _renderer->setFiltVal(frac);
}
