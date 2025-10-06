#ifndef KONTUR_A813_H
#define KONTUR_A813_H

#include "include/drive/drive.h"
#include "include/connections/connectionComBU.h"
#include <QPointer>

class Kontur_A813 : public Drive
{

public:
    Kontur_A813(QPointer<Connection> &connection);
    ~Kontur_A813() override;

    QString getSerial() override;
    bool checkConnection() override;
    void setGetPosition(const double &azimInDeg,
                        const double &tiltInDeg,
                        double &azimOutDeg,
                        double &tiltOutDeg) override;
    void setPosition(const double azimInDeg,
                     const double tiltInDeg) override;
};

#endif // KONTUR_A813_H
