#ifndef ISOSURFACEPANEL_H
#define ISOSURFACEPANEL_H

#include <QWidget>

class IsosurfaceRenderer;
namespace Ui {
class IsosurfacePanel;
}

class IsosurfacePanel : public QWidget
{
    Q_OBJECT

public:
    explicit IsosurfacePanel(IsosurfaceRenderer* rndr,QWidget *parent = nullptr);
    ~IsosurfacePanel();

private slots:
    void on_shadingCB_stateChanged(int state);

    void on_valSlider_sliderMoved(int position);

private:
    Ui::IsosurfacePanel *_ui;
    IsosurfaceRenderer* _renderer;
};

#endif // ISOSURFACEPANEL_H
