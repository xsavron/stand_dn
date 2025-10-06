#ifndef CONNECTIONCOMUSB_H
#define CONNECTIONCOMUSB_H

#include "include/connections/connection.h"

class ConnectionComUSB : public Connection
{
public:
    ConnectionComUSB(const QString &portName, const qint32 &baudRate);
    ~ConnectionComUSB();
    bool isConnected();
    QString io(QString);

private:
    QString portName_;
    qint32 baudRate_;
    QSerialPort *comSocket_;
    QString response_;
};

#endif // CONNECTIONCOMUSB_H
