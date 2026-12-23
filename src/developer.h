#ifndef DEVELOPER_H
#define DEVELOPER_H

#include <QDialog>

namespace Ui {
class DeveloperDialog;
}

class DeveloperDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DeveloperDialog(QWidget *parent = nullptr);
    ~DeveloperDialog();

private:
    Ui::DeveloperDialog *ui;
};

#endif // DESENVOLVEDOR_H
