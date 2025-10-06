#ifndef INSTRUMENT_H
#define INSTRUMENT_H

#include <QObject>
#include <QPointer>
#include "include/connections/connection.h"

class Instrument : public QObject
{
    Q_OBJECT

public:
    Instrument(QPointer<Connection> &connection);
    virtual ~Instrument();
    virtual int preSet() = 0;
    virtual int finalSet() = 0;
    virtual int checkConnection() = 0;

    virtual int setFreqArray(double *, int *, const int);
    virtual int setDataMem();
    virtual int setRFKhz(const int &rf);

    enum SwitchType {on, off};
    virtual int turnAverage(const SwitchType &switcher);

//    virtual double *getFreqArray();
    virtual int getPower(double **, const int&);
    virtual int getFreqArraySize();
    virtual double getRFKhz();

protected:
    QPointer<Connection> connection_;

signals:
    void echo(QString);
};

#endif // INSTRUMENT_H
