#ifndef CONNECTIONLANRS_H
#define CONNECTIONLANRS_H

#include "include/connections/connection.h"
#include <QHostInfo>

class ConnectionLanRS : public Connection
{
public:
    ConnectionLanRS(QString hostName, quint16 port);
    ~ConnectionLanRS();
    bool isConnected();
    QString io(QString);
    int try_io(QString&, int &i, QString&);

private:
    QTcpSocket *lanSocket_;
    QString response_;
    QString hostName_;
    quint16 port_;
    const int connection_timeout_ = 200; // ms
    const int write_timeout_ = 2000; // ms
    const int read_timeout_ = 2000; // ms
};

#endif // CONNECTIONLANRS_H
