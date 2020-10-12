#include "MainWindow.h"
#include "ui_MainWindow.h"



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , _ui(new Ui::MainWindow)
    ,_currentRenderer(-1)
{
    _ui->setupUi(this);

    //initialize various views
    _renderers = GetDefaultRenderers(_ui->glDataView);

    QStackedWidget* stack = _ui->viewPanelsStack;
    for (auto rPtr : _renderers)
    {
        QWidget* panel = rPtr->GetPanel(stack);
        stack->addWidget(panel);
        _ui->renderCombo->addItem(QString::fromStdString(rPtr->GetLabel()));

    }
}

MainWindow::~MainWindow()
{
    delete _ui;
    for (auto rPtr: _renderers)
        delete rPtr;
}


void MainWindow::on_renderCombo_currentIndexChanged(int index)
{
    _ui->viewPanelsStack->setCurrentIndex(index);
    _currentRenderer=index;
    _ui->glDataView->SetRenderer(_renderers[_currentRenderer]);
    _ui->descriptLbl->setText(QString::fromStdString(_renderers[_currentRenderer]->GetDescription()));

}

void MainWindow::on_frontButton_clicked()
{
    _ui->glDataView->ResetPosition();
    _ui->glDataView->update();
}

void MainWindow::on_drawCageCB_toggled(bool checked)
{
    _ui->glDataView->drawCage(checked);
}

void MainWindow::on_topButton_clicked()
{
    _ui->glDataView->ResetPosition();
    _ui->glDataView->UpdateYRot(45.f);
    _ui->glDataView->update();
}

void MainWindow::on_rightButton_clicked()
{
    _ui->glDataView->ResetPosition();
    _ui->glDataView->UpdateXRot(45.f);
    _ui->glDataView->update();
}

void MainWindow::on_backButton_clicked()
{
    _ui->glDataView->ResetPosition();
    _ui->glDataView->UpdateXRot(90.f);
    _ui->glDataView->update();
}

void MainWindow::on_bottomButton_clicked()
{
    _ui->glDataView->ResetPosition();
    _ui->glDataView->UpdateYRot(-45.f);
    _ui->glDataView->update();
}

void MainWindow::on_leftButton_clicked()
{
    _ui->glDataView->ResetPosition();
    _ui->glDataView->UpdateXRot(-45.f);
    _ui->glDataView->update();
}

void MainWindow::on_modeCombo_currentIndexChanged(int index)
{
    _ui->glDataView->useLerp(index==0);
    _ui->glDataView->update();
}
