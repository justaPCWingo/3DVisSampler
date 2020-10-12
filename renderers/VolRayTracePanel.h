#pragma once

#include <QWidget>

namespace Ui {
class VolRayTracePanel;
}

class VolRayTracePanel : public QWidget
{
    Q_OBJECT

public:
    explicit VolRayTracePanel(QWidget *parent = nullptr);
    ~VolRayTracePanel();

private:
    Ui::VolRayTracePanel *ui;
};

