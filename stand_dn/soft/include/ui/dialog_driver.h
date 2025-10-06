#ifndef DIALOG_DRIVER_H
#define DIALOG_DRIVER_H

#include <QDialog>

namespace Ui {
class Dialog_driver;
}

class Dialog_driver : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_driver(QWidget *parent = nullptr);
    ~Dialog_driver();
    void open();

private slots:
    void on_cb_drivers_currentIndexChanged(int index);
    void on_pb_edit_clicked();
    void on_pb_save_clicked();

private:
    Ui::Dialog_driver *ui;
    void set_enable_all(bool enable);
    void get_settings(const int &idx);
    void save_settings();
};

#endif // DIALOG_DRIVER_H
