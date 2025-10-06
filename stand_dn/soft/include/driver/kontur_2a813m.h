#ifndef KONTUR_2A813M_H
#define KONTUR_2A813M_H

#include "include/driver/driver.h"

class Kontur_2A813M : public Driver
{

public:
    Kontur_2A813M(QPointer<Connection> &connection);
    ~Kontur_2A813M();

    QString getSerial();
    bool checkConnection();

    void getRawCenter(int &azimRawCenter, int &tiltRawCenter);
    void saveRawCenter(const int &azimNewRawCenter, const int &tiltNewRawCenter);
    bool test();
    void setGetPosition(const double &azimInDeg, const double &tiltInDeg, double &azimOutDeg, double &tiltOutDeg);
    void setPosition(const double azimInDeg, const double tiltInDeg);
    double getPower();
    void getUnitSigns(int &, int &);

    double toDegree(const double &inRaw);
    int toRaw(const double &inDegree);

private:
    void get_settings();
};

#endif // KONTUR_2A813M_H
