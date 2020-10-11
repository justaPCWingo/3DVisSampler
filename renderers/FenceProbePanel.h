#pragma once

#include <QWidget>
#include <QSlider>

class FenceProbeRenderer;

namespace Ui {
class FenceProbePanel;
}

class FenceProbePanel : public QWidget
{
    Q_OBJECT

public:
    explicit FenceProbePanel(FenceProbeRenderer *rndr, QWidget *parent = nullptr);
    ~FenceProbePanel();

private slots:
    void on_xProbeSlider_valueChanged(int value);

    void on_yProbeSlider_valueChanged(int value);

    void on_zProbeSlider_valueChanged(int value);

    void on_minSlider_valueChanged(int value);

    void on_maxSlider_valueChanged(int value);

private:
    void probeSlider_valueChanged(int value, int probeInd, QSlider *slider);
    Ui::FenceProbePanel *_ui;

    FenceProbeRenderer* _renderer;
};

