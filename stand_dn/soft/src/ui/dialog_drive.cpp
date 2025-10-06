#include "include/ui/dialog_drive.h"
#include "ui_dialog_drive.h"
#include "include/sys/settings.h"
#include <QMetaEnum>
#include <QMetaObject>

Dialog_drive::Dialog_drive(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog_drive)
{
    ui->setupUi(this);

    const QMetaEnum meta = QMetaEnum::fromType<sys::settings::Drive_name>();

    ui->cb_drives->addItem( QString::fromLatin1(meta.valueToKey( sys::settings::_1A813M )) );
    ui->cb_drives->addItem( QString::fromLatin1(meta.valueToKey( sys::settings::_2A813M )) );
    ui->cb_drives->addItem( QString::fromLatin1(meta.valueToKey( sys::settings::_1A813SV )) );
}

Dialog_drive::~Dialog_drive()
{
    delete ui;
}

void Dialog_drive::open()
{
    set_enable_all( false );

    on_cb_drives_currentIndexChanged( ui->cb_drives->currentIndex() );
    this->show();
}

void Dialog_drive::on_cb_drives_currentIndexChanged(int index)
{
    get_settings( index );
}

void Dialog_drive::on_pb_edit_clicked()
{
    set_enable_all( true );
}

void Dialog_drive::on_pb_save_clicked()
{
    set_enable_all( false );
    save_settings();
}

void Dialog_drive::set_enable_all(bool enable)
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

void Dialog_drive::get_settings(const int &idx)
{
    sys::settings::Drive_name drv = static_cast<sys::settings::Drive_name>( idx );
    ui->sb_freq->setValue( sys::settings::get_drive_freq( drv ) );
    ui->le_litera->setText( sys::settings::get_drive_litera( drv ) );
}

void Dialog_drive::save_settings()
{
    sys::settings::Drive_name drv =
        static_cast<sys::settings::Drive_name>( ui->cb_drives->currentIndex() );
    int freq = ui->sb_freq->value();
    QString litera = ui->le_litera->text();

    sys::settings::save_drive_freq( drv, freq);
    sys::settings::save_drive_litera( drv, litera);
}
