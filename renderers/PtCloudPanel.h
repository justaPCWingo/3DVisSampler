#pragma once

#include <QWidget>

class PtCloudRenderer;
namespace Ui {
class PtCloudPanel;
}

class PtCloudPanel : public QWidget
{
    Q_OBJECT

public:
    explicit PtCloudPanel(PtCloudRenderer* rndr,QWidget *parent = nullptr);
    ~PtCloudPanel();

private slots:
    void on_minSlider_valueChanged(int value);

    void on_maxSlider_valueChanged(int value);

    void on_jitterCB_toggled(bool checked);

private:
    Ui::PtCloudPanel *_ui;
    PtCloudRenderer* _renderer;
};

