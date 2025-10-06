#ifndef KONTUR_A813M_H
#define KONTUR_A813M_H

#include "include/driver/driver.h"

class Kontur_A813M : public Driver
{

public:
    Kontur_A813M(QPointer<Connection> &connection);
    ~Kontur_A813M();

    QString getSerial();
    bool checkConnection();

    void getRawCenter(int &azimRawCenter, int &tiltRawCenter);
    void saveRawCenter(const int &azimNewRawCenter, const int &tiltNewRawCenter);
    void setGetPosition(const double &azimInDeg, const double &tiltInDeg, double &azimOutDeg, double &tiltOutDeg);
    void setPosition(const double azimInDeg, const double tiltInDeg);
    double getPower();

    double toDegree(const double &inRaw);
    int toRaw(const double &inDegree);

private:
    void get_settings();
};

#endif // KONTUR_A813M_H
