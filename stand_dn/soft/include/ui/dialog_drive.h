#ifndef DIALOG_DRIVE_H
#define DIALOG_DRIVE_H

#include <QDialog>

namespace Ui {
class Dialog_drive;
}

class Dialog_drive : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_drive(QWidget *parent = nullptr);
    ~Dialog_drive();
    void open();

private slots:
    void on_cb_drives_currentIndexChanged(int index);
    void on_pb_edit_clicked();
    void on_pb_save_clicked();

private:
    Ui::Dialog_drive *ui;
    void set_enable_all(bool enable);
    void get_settings(const int &idx);
    void save_settings();
};

#endif // DIALOG_DRIVE_H
