#ifndef DIALOG_HOST_H
#define DIALOG_HOST_H

#include <QDialog>
#include <QSpinBox>

namespace Ui {
class Dialog_host;
}

class Dialog_host : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_host(QWidget *parent = nullptr);
    ~Dialog_host();
    void open();

private slots:
    void on_pb_edit_clicked();
    void on_pb_save_clicked();
    void on_ip_zvl_1_valueChanged(int arg1);
    void on_ip_zvl_2_valueChanged(int arg1);
    void on_ip_zvl_3_valueChanged(int arg1);
    void on_ip_zvl_4_valueChanged(int arg1);
    void on_ip_smb_1_valueChanged(int arg1);
    void on_ip_smb_2_valueChanged(int arg1);
    void on_ip_smb_3_valueChanged(int arg1);
    void on_ip_smb_4_valueChanged(int arg1);

private:
    Ui::Dialog_host *ui;
    void go_to_next_field(int arg, QSpinBox *next);
    void set_enable_all(bool enable);
    void string_2_host(const QString &ip_string, QSpinBox *ip1, QSpinBox *ip2,
                     QSpinBox *ip3, QSpinBox *ip4, QSpinBox *port);
    void host_2_string( const QSpinBox *ip1, const QSpinBox *ip2, const QSpinBox *ip3,
                     const QSpinBox *ip4, const QSpinBox *port, QString &ip_string);
};

#endif // DIALOG_HOST_H
