#ifndef KONTUR_A813_H
#define KONTUR_A813_H

#include "include/driver/driver.h"
#include "include/connections/connectionComBU.h"
#include <QPointer>

class Kontur_A813 : public Driver
{
public:
    Kontur_A813(QPointer<Connection> &connection);
    ~Kontur_A813();

    QString getSerial();
    bool checkConnection();
    void setGetPosition(const double &azimInDeg, const double &tiltInDeg, double &azimOutDeg, double &tiltOutDeg);
    void setPosition(const double azimInDeg, const double tiltInDeg);
};

#endif // KONTUR_A813_H
