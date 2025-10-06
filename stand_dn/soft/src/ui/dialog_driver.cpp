#include "include/ui/dialog_driver.h"
#include "ui_dialog_driver.h"
#include "include/sys/settings.h"

Dialog_driver::Dialog_driver(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog_driver)
{
    ui->setupUi(this);
}

Dialog_driver::~Dialog_driver()
{
    delete ui;
}

void Dialog_driver::open()
{
    set_enable_all( false );

    on_cb_drivers_currentIndexChanged( ui->cb_drivers->currentIndex() );
    this->show();
}

void Dialog_driver::on_cb_drivers_currentIndexChanged(int index)
{
    get_settings( index );
}

void Dialog_driver::on_pb_edit_clicked()
{
    set_enable_all( true );
}

void Dialog_driver::on_pb_save_clicked()
{
    set_enable_all( false );
    save_settings();
}

void Dialog_driver::set_enable_all(bool enable)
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

void Dialog_driver::get_settings(const int &idx)
{
    sys::settings::Driver_name drv = static_cast<sys::settings::Driver_name>( idx );
    ui->sb_freq->setValue( sys::settings::get_driver_freq( drv ) );
    ui->le_litera->setText( sys::settings::get_driver_litera( drv ) );
}

void Dialog_driver::save_settings()
{
    sys::settings::Driver_name drv =
        static_cast<sys::settings::Driver_name>( ui->cb_drivers->currentIndex() );
    int freq = ui->sb_freq->value();
    QString litera = ui->le_litera->text();

    sys::settings::save_driver_freq( drv, freq);
    sys::settings::save_driver_litera( drv, litera);
}
