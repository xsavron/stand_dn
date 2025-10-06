#include "include/connections/connection.h"

Connection::Connection()
{
    qDebug() << "Connection()";
}

Connection::~Connection()
{
    qDebug() << "~Connection()";
}

QString Connection::io(QString)
{
    return "";
}

void Connection::ioData(const double&, const double&, double &azimOut, double &tiltOut)
{
    azimOut = NAN;
    tiltOut = NAN;
}

void Connection::setRTS(bool)
{}

//QList<QSerialPortInfo> ports = QSerialPortInfo::availablePorts();

//foreach (const QSerialPortInfo &serialPortInfo, QSerialPortInfo::availablePorts())
//{
//ui->comboBox->addItem(serialPortInfo.portName());
//}
