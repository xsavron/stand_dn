#ifndef WAVEGUIDESWITCH_H
#define WAVEGUIDESWITCH_H

#include <QObject>
#include <QPointer>
#include "include/connections/connection.h"

class WaveguideSwitch: public QObject
{
    Q_OBJECT

private:
    QPointer<Connection> connection_;

public:
    WaveguideSwitch(QPointer<Connection> &connection);
    ~WaveguideSwitch();
    void attachTo(QString position);
};

#endif // WAVEGUIDESWITCH_H
