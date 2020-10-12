#pragma once
#include "renderers/renderers.h"
#include <QMainWindow>
#include <vector>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_frontButton_clicked();

    void on_renderCombo_currentIndexChanged(int index);

    void on_drawCageCB_toggled(bool checked);

    void on_topButton_clicked();

    void on_rightButton_clicked();

    void on_backButton_clicked();

    void on_bottomButton_clicked();

    void on_leftButton_clicked();

    void on_modeCombo_currentIndexChanged(int index);

private:
    Ui::MainWindow *_ui;

    RenderersArray _renderers;
    int _currentRenderer;
};
