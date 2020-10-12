#include "VolRayTracePanel.h"
#include "ui_VolRayTracePanel.h"

VolRayTracePanel::VolRayTracePanel(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::VolRayTracePanel)
{
    ui->setupUi(this);
}

VolRayTracePanel::~VolRayTracePanel()
{
    delete ui;
}
