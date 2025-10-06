#ifndef KONTUR_1A813SV_H
#define KONTUR_1A813SV_H

#include "include/drive/drive.h"

class Kontur_1A813SV : public Drive
{

public:
    Kontur_1A813SV(QPointer<Connection> &connection);
    ~Kontur_1A813SV() override;

    QString getSerial() override;
    bool checkConnection() override;

    void getRawCenter(int &azimRawCenter, int &tiltRawCenter) override;
    void saveRawCenter(const int &azimNewRawCenter,
                       const int &tiltNewRawCenter) override;
    bool test() override;
    void setGetPosition(const double &azimInDeg,
                        const double &tiltInDeg,
                        double &azimOutDeg,
                        double &tiltOutDeg) override;
    void setPosition(const double azimInDeg,
                     const double tiltInDeg) override;
    double getPower() override;
    void getUnitSigns(int &, int &) override;

    int get_center_freq() override;
};

#endif // KONTUR_1A813SV_H
