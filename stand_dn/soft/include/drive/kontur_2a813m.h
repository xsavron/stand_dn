#ifndef KONTUR_2A813M_H
#define KONTUR_2A813M_H

#include "include/drive/drive.h"

class Kontur_2A813M : public Drive
{

public:
    Kontur_2A813M(QPointer<Connection> &connection);
    ~Kontur_2A813M() override;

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

#endif // KONTUR_2A813M_H
