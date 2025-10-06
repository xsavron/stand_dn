#ifndef CONNECTIONCOMBU_H
#define CONNECTIONCOMBU_H

#include "include/connections/connection.h"

class ConnectionComBU : public Connection
{

public:
    ConnectionComBU(const QString &portName);
    ~ConnectionComBU();
    bool isConnected();
    void ioData(const double &azimIn, const double &tiltIn, double &azimOut, double &tiltOut);
    void setRTS(bool state);

private:
    QString portName_;
    QSerialPort *comSocket_;
    QByteArray buffer_;
    int16_t timeout_;
};

#endif // CONNECTIONCOMBU_H
