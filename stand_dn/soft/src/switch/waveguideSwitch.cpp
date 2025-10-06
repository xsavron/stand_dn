#include "include/switch/waveguideSwitch.h"
#include <QPointer>

WaveguideSwitch::WaveguideSwitch(QPointer<Connection> &connection) : connection_(connection)
{
    qDebug() << "WaveguideSwitch()";
}

WaveguideSwitch::~WaveguideSwitch()
{
    if (connection_) {
        delete connection_;
    }
    qDebug() << "~WaveguideSwitch()";
}

void WaveguideSwitch::attachTo(QString position)
{
    if (position == "antenna") {
        connection_->setRTS(true);
    }
    if (position == "rupor") {
        connection_->setRTS(false);
    }
}
