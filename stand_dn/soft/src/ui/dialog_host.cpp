#include "include/ui/dialog_host.h"
#include "ui_dialog_host.h"
#include "include/sys/settings.h"

Dialog_host::Dialog_host(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog_host)
{
    ui->setupUi(this);
}

Dialog_host::~Dialog_host()
{
    delete ui;
}

void Dialog_host::open()
{
    set_enable_all( false );

    string_2_host(sys::settings::get_host_zvl_13(), ui->ip_zvl_1, ui->ip_zvl_2,
                ui->ip_zvl_3, ui->ip_zvl_4, ui->port_zvl);
    string_2_host(sys::settings::get_host_smb_100a(), ui->ip_smb_1, ui->ip_smb_2,
                ui->ip_smb_3, ui->ip_smb_4, ui->port_smb);

    this->show();
}

void Dialog_host::on_pb_edit_clicked()
{
    set_enable_all( true );
}

void Dialog_host::on_pb_save_clicked()
{
    set_enable_all( false );

    QString host_zvl_string;
    host_2_string( ui->ip_zvl_1, ui->ip_zvl_2, ui->ip_zvl_3,
                ui->ip_zvl_4, ui->port_zvl, host_zvl_string);
    sys::settings::save_host_zvl_13(host_zvl_string);

    QString host_smb_string;
    host_2_string( ui->ip_smb_1, ui->ip_smb_2, ui->ip_smb_3,
                ui->ip_smb_4, ui->port_smb, host_smb_string);
    sys::settings::save_host_smb_100a(host_smb_string);
}

void Dialog_host::set_enable_all(bool enable)
{
    ui->frame_main->setEnabled(enable);

    ui->pb_save->setEnabled( enable);
    ui->pb_edit->setEnabled( !enable);

    if ( enable )
    {
        ui->pb_save->setFocus();
    }
    else
    {
        ui->pb_edit->setFocus();
    }
}

void Dialog_host::string_2_host(const QString &ip_string, QSpinBox *ip1, QSpinBox *ip2,
                 QSpinBox *ip3, QSpinBox *ip4, QSpinBox *port)
{
    QStringList splitted = ip_string.split(":");
    QStringList ip = splitted.at(0).split(".");
    ip1->setValue( ip.at(0).toInt() );
    ip2->setValue( ip.at(1).toInt() );
    ip3->setValue( ip.at(2).toInt() );
    ip4->setValue( ip.at(3).toInt() );
    port->setValue( splitted.at(1).toInt() );
}

void Dialog_host::host_2_string( const QSpinBox *ip1, const QSpinBox *ip2, const QSpinBox *ip3,
                 const QSpinBox *ip4, const QSpinBox *port, QString &ip_string)
{
    ip_string = QString("%1.%2.%3.%4:%5").arg(ip1->value()).arg(ip2->value())
                    .arg(ip3->value()).arg(ip4->value()).arg(port->value());
}

void Dialog_host::go_to_next_field(int arg, QSpinBox *next)
{
    if (arg>99)
    {
        next->setFocus();
        next->selectAll();
    }
}


void Dialog_host::on_ip_zvl_1_valueChanged(int arg1)
{
    go_to_next_field( arg1, ui->ip_zvl_2 );
}

void Dialog_host::on_ip_zvl_2_valueChanged(int arg1)
{
    go_to_next_field( arg1, ui->ip_zvl_3 );
}

void Dialog_host::on_ip_zvl_3_valueChanged(int arg1)
{
    go_to_next_field( arg1, ui->ip_zvl_4 );
}

void Dialog_host::on_ip_zvl_4_valueChanged(int arg1)
{
    go_to_next_field( arg1, ui->port_zvl );
}


void Dialog_host::on_ip_smb_1_valueChanged(int arg1)
{
    go_to_next_field( arg1, ui->ip_smb_2 );
}

void Dialog_host::on_ip_smb_2_valueChanged(int arg1)
{
    go_to_next_field( arg1, ui->ip_smb_3 );
}

void Dialog_host::on_ip_smb_3_valueChanged(int arg1)
{
    go_to_next_field( arg1, ui->ip_smb_4 );
}

void Dialog_host::on_ip_smb_4_valueChanged(int arg1)
{
    go_to_next_field( arg1, ui->port_smb );
}
