#include "PtCloudPanel.h"
#include "ui_PtCloudPanel.h"

PtCloudPanel::PtCloudPanel(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PtCloudPanel)
{
    ui->setupUi(this);
}

PtCloudPanel::~PtCloudPanel()
{
    delete ui;
}
