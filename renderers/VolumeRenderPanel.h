#pragma once

#include <QWidget>

namespace Ui {
class VolumeRenderPanel;
}
class VolRayTraceRenderer;

class VolumeRenderPanel : public QWidget
{
    Q_OBJECT

public:
    explicit VolumeRenderPanel(VolRayTraceRenderer* rndr, QWidget *parent = nullptr);
    ~VolumeRenderPanel();

private slots:
    void on_minSlider_valueChanged(int value);
    void on_maxSlider_valueChanged(int value);

    void on_sampleSpinner_valueChanged(int arg1);

    void on_opacSlider_valueChanged(int value);

    void on_opacCB_toggled(bool checked);

private:
    Ui::VolumeRenderPanel *_ui;

    VolRayTraceRenderer* _renderer;
};

