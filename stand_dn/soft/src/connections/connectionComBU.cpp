#include "include/connections/connectionComBU.h"

ConnectionComBU::ConnectionComBU(const QString &portName) : portName_(portName)
{
    qDebug() << "ConnectionComBU()";

    // Настройки com сокета
    comSocket_ = new QSerialPort(this);
    comSocket_->setPortName(portName_);

    if (comSocket_->open(QIODevice::ReadWrite)) { // Открытие сокета
        comSocket_->setBaudRate(QSerialPort::Baud19200);
        comSocket_->setStopBits(QSerialPort::TwoStop);
        comSocket_->setDataBits(QSerialPort::Data8);
        comSocket_->setParity(QSerialPort::NoParity);
        comSocket_->setFlowControl(QSerialPort::NoFlowControl);
        comSocket_->setDataTerminalReady(false); // антенный переключатель в состояние рупор
    }
    timeout_ = 50;
    buffer_.resize(4); // Установка размера отправляемых и принимаемых сообщений (4 байта)
}

ConnectionComBU::~ConnectionComBU()
{
    buffer_.resize(0);
    if (this->isConnected()) {
        comSocket_->close();
    }
    delete comSocket_;
    qDebug() << "~ConnectionComBU()";
}

bool ConnectionComBU::isConnected()
{
    if (comSocket_->isOpen()) {
        return true;
    }
    else {
        return false;
    }
}

void ConnectionComBU::ioData(const double &azimIn, const double &tiltIn, double &azimOut, double &tiltOut)
{
    int azim16 = round(azimIn*1024.0/60.0);
    int tilt16 = round(tiltIn*1800.0/30.0)+2048.0;

    // Формирование сообщения (порядок байтов little-endian начиная с младшего и заканчивая старшим)
    // Сообщение вида 0xAn..Ao (где An - старший байт) cформируется так: 0x buffer_[0] buffer_[1] buffer_[2] buffer_[3]
    buffer_[0] = (azim16 >> 4 & 0xFF); // Старший байт
    buffer_[1] = ((azim16 & 0xF) << 4 | (tilt16 & 0xF));
    buffer_[2] = 0x00;
    buffer_[3] = (tilt16 >> 4 & 0xFF); // Младший байт

    // Отправка сообщения
    comSocket_->write(buffer_,4); // Отправка сообщения в сокет
    comSocket_->waitForBytesWritten(100); // Ожидание записи в буфер обмена

    azim16 = 0;
    tilt16 = 0;
    buffer_.clear();

    // Прием ответа
    if(comSocket_->waitForReadyRead(timeout_)) { // Если в канале есть данные
        buffer_ = comSocket_->readAll();
        while(comSocket_->waitForReadyRead(timeout_)) {
            buffer_ += comSocket_->readAll();

            if ( (QString)buffer_.data() == "" ) {
                // Редкий случай: попытка получить данные от драйвера, при этом БУ подключён
                // и запитан, но драйвер к БУ не подключён, поэтому БУ (САМ!!!) выдаёт пустоту,
                // но это не значит, что канал связи с драйвером установлен - драйвера то нет.
                break;
            }
        }

        if (buffer_.size() == 4) { // Если размер принятых данных = 4 байта
            // Парсер ответа
            // buffer_[0] - старший байт, buffer_[3] - младший байт
            azim16 = ( ((buffer_[0] << 4) & 0x0FF0) | ((buffer_[1] >> 4) & 0xF) );
            tilt16 = ( ((buffer_[2] << 4) & 0x0FF0) | ((buffer_[3] >> 4) & 0xF) );

            if (azim16>2048) { azim16 -= 4096; }
            if (tilt16>2048) { tilt16 -= 4096; }

            azimOut = azim16*60.0/1024.0;
            tiltOut = tilt16*30.0/1800.0;

            return;
        }
    }

    azimOut = NAN;
    tiltOut = NAN;

    qDebug()<< "buffer_.data() = " << buffer_.data();
    qDebug()<< "buffer_.size() = " << buffer_.size();
}

void ConnectionComBU::setRTS(bool state)
{
    comSocket_->setRequestToSend(state ? true : false);
}
