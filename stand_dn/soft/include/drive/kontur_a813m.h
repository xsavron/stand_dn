#ifndef KONTUR_A813M_H
#define KONTUR_A813M_H

#include "include/drive/drive.h"

class Kontur_A813M : public Drive
{

public:
    Kontur_A813M(QPointer<Connection> &connection);
    ~Kontur_A813M() override;

    QString getSerial() override;
    bool checkConnection() override;

    void setGetPosition(const double &azimInDeg,
                        const double &tiltInDeg,
                        double &azimOutDeg,
                        double &tiltOutDeg) override;
    void setPosition(const double azimInDeg,
                     const double tiltInDeg) override;
};

#endif // KONTUR_A813M_H
