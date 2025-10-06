#include "include/connections/connectionComTechnology.h"
#include <QRegExp>

ConnectionComTechnology::ConnectionComTechnology(const QString &portName) : portName_(portName)
{
    qDebug() << "ConnectionComTechnology()";
    comSocket_ = new QSerialPort(this);
    comSocket_->setPortName(portName_);
    comSocket_->setBaudRate(QSerialPort::Baud115200);
    comSocket_->setStopBits(QSerialPort::OneStop);
    comSocket_->setDataBits(QSerialPort::Data8);
    comSocket_->setParity(QSerialPort::NoParity);
    comSocket_->setFlowControl(QSerialPort::NoFlowControl);
    comSocket_->open(QIODevice::ReadWrite); // Открытие сокета
}

ConnectionComTechnology::~ConnectionComTechnology()
{
    if (this->isConnected()) {
        comSocket_->close();
    }
    delete comSocket_;
    qDebug() << "~ConnectionComTechnology()";
}

bool ConnectionComTechnology::isConnected()
{
    if (comSocket_->isOpen()) {
        return true;
    }
    else {
        return false;
    }
}

QString ConnectionComTechnology::io(QString command)
{
    response_ = ""; // Сброс ответа

    if (this->isConnected()) { // Если соединение установлено, то ...
        command += "\n"; // Добавление признака конца команды
        QRegExp rx(".*\n\r>$"); // Кризнак конца сообщения
        int timeout = 100; // Инициализация таймаута
        int i = 0; // Инициализация счетчика попыток считывания
        boolean isValid = false; // Флаг наличия корректного сообщения

        // Отправка команды
        comSocket_->write(command.toUtf8()); // Отправка сообщения в сокет
        comSocket_->waitForBytesWritten(timeout); // Ожидание приёма ответа из сокета

        // Прием ответа из сокета
        forever { // Циклическикое повторение попыток чтения данных
            response_ += comSocket_->readAll(); // Добавление считанных данных в поле response_
            i++; // Инкрементация счетчика попыток чтения

            if (rx.exactMatch(response_)) { // Если сообщение имеет достоверный признак конца сообщения
                isValid = true; // Сообщение признаётся достоверным
                break;
            }
            if (!comSocket_->waitForReadyRead(timeout)) { // Если новые данные не появляются дольше таймаута
                break;
            }
            if (i>50) { // Если сообщение слишком длинное без признака конца сообщения
                break;
            }
        }
        qDebug() << "comSocket_->io: "<< response_;

        // Проверка корректности принятого сообщения
        if (isValid) { // Если принтое сообщение достоверно, то ...
            // Парсер ответа отделяет ответ от служебных символов
            response_.replace(QRegExp(".* (?=.*)|\n\r>").cap(1),"");
        }
        else { // ... иначе
            response_ = "";
        }
    } // if

    return response_;
}
