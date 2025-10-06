#include "include/instrument/smb100a.h"

SMB100A::SMB100A(QPointer<Connection> &connection)   : Instrument(connection)
{
    qDebug() << "SMB100A()";
}

SMB100A::~SMB100A()
{
    qDebug() << "~SMB100A()";
    //delete connection_;
}

int SMB100A::preSet()
{
    if ( checkConnection() ) {
        // Сохранение текущих настроек прибора

        //connection_->io("*SAV 0; *WAI"); // Сохранение настроек в промежуточную память с номером 0
        //connection_->io("MMEM:STOR:STAT 0, '/var/user/before_kdn_run.savrcltxt'; *WAI"); // Сохранение настроек из промежуточной памяти в файл

        // Сохранение текущих настроек прибора
        connection_->io(":MMEMory:STORe:STATe 1, \'/var/user/before_kdn_run.savrcltxt\'; *WAI"); // Сохранение настроек из промежуточной памяти в файл

        connection_->io("*RST;*CLS; *WAI"); // Сброс всех настроек
        connection_->io("FREQ 9350MHz; *WAI"); // Частота
        connection_->io(":POW -50; *WAI"); // Уровень мощности
        connection_->io("OUTP ON; *WAI"); // Выход ВЧ вкл.
    }
    return 1;
}

int SMB100A::finalSet()
{
    if (checkConnection() == true) {
        connection_->io(":MMEMory:LOAD:STATe 1, \'/var/user/before_kdn_run.savrcltxt\'; *WAI");
        connection_->io("*RCL 1; *WAI"); // Загрузка настроек из памяти
    }
    return 1;
}

int SMB100A::checkConnection()
{
    try {
        if ( ! connection_->io("*IDN?").isEmpty() ) { // Если на запрос IDN прибор ответил, то ...
            //qDebug() << "SMB100A::checkConnection = true";
            return 1;
        }
        else { // ... иначе
            //qDebug() << "SMB100A::checkConnection = false";
            return 0;
        }

    } catch (...) {
        qDebug() << "SMB100A::checkConnection() catch exeption";
        return 0;
    }
}

int SMB100A::setRFKhz(const int &rf)
{
    if ( ! checkConnection() ) {
        return 0;
    }

    try {
        connection_->io("FREQ " + QString::number(rf) + "KHz; *WAI"); // Частота
        return 1;

    } catch (...) {
        qDebug() << "SMB100A::setRFKhz() catch exeption";
        return 0;
    }
}

double SMB100A::getRFKhz()
{
    if ( checkConnection() ) {
        return connection_->io("FREQ?; *WAI").toDouble() * 1e-3;
    }
    return 0.0;
}
