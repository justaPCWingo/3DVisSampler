#pragma once

#include <QWidget>

namespace Ui {
class PtCloudPanel;
}

class PtCloudPanel : public QWidget
{
    Q_OBJECT

public:
    explicit PtCloudPanel(QWidget *parent = nullptr);
    ~PtCloudPanel();

private:
    Ui::PtCloudPanel *ui;
};

