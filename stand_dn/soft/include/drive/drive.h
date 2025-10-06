#ifndef DRIVE_H
#define DRIVE_H

#include <stddef.h>
#include <stdint.h>

#include <QObject>
#include <QPointer>
#include "include/connections/connection.h"

#include <QDebug>
#include <QColor>
#include <QThread>
#include <math.h>

class Drive : public QObject
{
    Q_OBJECT

public:
    Drive(QPointer<Connection> &connection);
    virtual ~Drive();   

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

private:
    const QString fail_msg_ = "This drive do not implement method ";
    const double code2deg_factor_ = 360.0/4096.0;
    const double deg2code_factor_ = 4096.0/360.0;
};

#endif // DRIVE_H
