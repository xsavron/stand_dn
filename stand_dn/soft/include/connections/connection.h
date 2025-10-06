#ifndef CONNECTION_H
#define CONNECTION_H

#include <QDebug> // qDedug()
#include <windows.h> // Sleep()
#include <QtSerialPort/QSerialPort>
#include <QTcpSocket>
#include <QAbstractSocket>
#include <QThread>
#include <math.h>
#include <iostream>

using namespace std;

class Connection : public QObject
{
    Q_OBJECT
public:
    Connection();

    ~Connection();
    virtual bool isConnected() = 0;
    virtual QString io(QString);
    virtual void ioData(const double&, const double&, double &azimOut, double &tiltOut);
    virtual void setRTS(bool state);

    /*bool isConnected();
    QString io(QString);
    void ioData(const double&, const double&, double &azimOut, double &tiltOut);
    void setDTR(bool state);

    void test();*/
};

#endif // CONNECTION_H
