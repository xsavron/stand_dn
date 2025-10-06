#ifndef SMB100A_H
#define SMB100A_H

#include "include/instrument/instrument.h"

class SMB100A : public Instrument
{

public:
    SMB100A(QPointer<Connection> &connection);
    ~SMB100A();

private:
    int preSet();
    int finalSet();
    int checkConnection();
    int setRFKhz(const int &rf);
    double getRFKhz();
};

#endif // SMB100A_H
