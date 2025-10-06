#include "include/connections/ConnectionComUSB.h"
#include <QRegExp>

ConnectionComUSB::ConnectionComUSB(const QString &portName, const qint32 &baudRate) : portName_(portName), baudRate_(baudRate)
{
    qDebug() << "ConnectionComUSB()";
    comSocket_ = new QSerialPort(this);
    comSocket_->setPortName(portName_);
    comSocket_->setBaudRate(baudRate_);
    comSocket_->setStopBits(QSerialPort::OneStop);
    comSocket_->setDataBits(QSerialPort::Data8);
    comSocket_->setParity(QSerialPort::NoParity);
    comSocket_->setFlowControl(QSerialPort::NoFlowControl);
    comSocket_->open(QIODevice::ReadWrite); // Открытие порта

    /*if (serial->open(...)) {
        ...
        if (!serial->setBaudRate(230400))
            return false;
        ...
    }*/
}

ConnectionComUSB::~ConnectionComUSB()
{
    if (this->isConnected()) {
        comSocket_->close();
    }
    delete comSocket_;
    qDebug() << "~ConnectionComUSB()";
}

bool ConnectionComUSB::isConnected()
{
    if (comSocket_->isOpen()) {
        return true;
    }
    else {
        return false;
    }
}

QString ConnectionComUSB::io(QString command)
{
    command += "\r";
    response_ = "";

    if (this->isConnected()) {
        // Отправка команды
        comSocket_->write(command.toUtf8()); // Отправка сообщения в порт
        comSocket_->waitForBytesWritten(200); // Задержка приёма ответа из порта

        // Прием ответа из порта
        for (int i = 0; i<200; i++) {
            comSocket_->waitForReadyRead(1); // Проталкивание буфера
            response_ += comSocket_->readAll(); // Запись ответа в поле response

            // Обработка ответа
            if (response_.contains("\r\n>")) { // Если радар ответил на запрос, то ...
                //qDebug() << "socketComUSB: "<< response_;
                // Парсер ответа отделяет ответ от служебных символов
                response_.replace(QRegExp(".* (?=.*)|\r\n>").cap(1),"");

                break; // ... выход из цикла
            }
        } // for
    } // if
    return response_;
}
