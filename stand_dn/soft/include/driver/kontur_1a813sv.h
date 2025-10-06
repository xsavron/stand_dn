#ifndef KONTUR_1A813SV_H
#define KONTUR_1A813SV_H

#include "include/driver/driver.h"

class Kontur_1A813SV : public Driver
{

public:
    Kontur_1A813SV(QPointer<Connection> &connection);
    ~Kontur_1A813SV();

    QString getSerial();
    bool checkConnection();

    void getRawCenter(int &azimRawCenter, int &tiltRawCenter);
    void saveRawCenter(const int &azimNewRawCenter, const int &tiltNewRawCenter);
    void setGetPosition(const double &azimInDeg, const double &tiltInDeg, double &azimOutDeg, double &tiltOutDeg);
    void setPosition(const double azimInDeg, const double tiltInDeg);
    double getPower();
    void getUnitSigns(int &, int &);

    double toDegree(const double &inRaw);
    int toRaw(const double &inDegree);

private:
    void get_settings();
};

#endif // KONTUR_1A813SV_H
