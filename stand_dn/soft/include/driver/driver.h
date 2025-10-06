#ifndef DRIVER_H
#define DRIVER_H

#include <stddef.h>
#include <stdint.h>

#include <QObject>
#include <QPointer>
#include "include/connections/connection.h"

#include <QDebug> // qDedug()
#include <QColor>
#include <QThread>
#include <math.h>


class Driver : public QObject
{
    Q_OBJECT

public:
    Driver(QPointer<Connection> &connection);
    virtual ~Driver();   

    virtual QString getSerial() = 0;
    virtual bool checkConnection() = 0;

    virtual void getRawCenter(int &, int &);

    virtual void setGetPosition(const double &, const double &, double &, double &);
    virtual void setPosition(const double, const double);
    virtual double getPower();

    virtual void getUnitSigns(int &, int &);

    virtual void saveRawCenter(const int &, const int &);
    virtual bool test();

    virtual double toDegree(const double &);
    virtual int toRaw(const double &);

    virtual int get_center_freq();

protected:
    QPointer<Connection> connection_;
    QString crc32coder(QString codeStr);
    int center_freq_ = 9350;
    QString litera_ = "1 1";
};

#endif // DRIVER_H
