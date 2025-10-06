#ifndef KONTUR_1A813M_H
#define KONTUR_1A813M_H

#include "include/drive/drive.h"

class Kontur_1A813M : public Drive
{

public:
    Kontur_1A813M(QPointer<Connection> &connection);
    ~Kontur_1A813M() override;

    virtual QString getSerial() override;
    virtual bool checkConnection() override;

    virtual void getRawCenter(int &azimRawCenter, int &tiltRawCenter) override;
    virtual void saveRawCenter(const int &azimNewRawCenter,
                               const int &tiltNewRawCenter) override;
    virtual bool test() override;
    virtual void setGetPosition(const double &azimInDeg,
                                const double &tiltInDeg,
                                double &azimOutDeg,
                                double &tiltOutDeg) override;
    virtual void setPosition(const double azimInDeg,
                             const double tiltInDeg) override;
    virtual double getPower() override;
    virtual void getUnitSigns(int &, int &) override;

    virtual int get_center_freq() override;
};

#endif // KONTUR_1A813M_H
