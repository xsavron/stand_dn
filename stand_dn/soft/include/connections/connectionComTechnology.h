#ifndef CONNECTIONCOMTECHNOLOGY_H
#define CONNECTIONCOMTECHNOLOGY_H

#include "include/connections/connection.h"

class ConnectionComTechnology : public Connection
{
public:
    ConnectionComTechnology(const QString &portName);
    ~ConnectionComTechnology();
    bool isConnected();
    QString io(QString);

private:
    QString portName_;
    QSerialPort *comSocket_;
    QString response_;
};

#endif // CONNECTIONCOMTECHNOLOGY_H
