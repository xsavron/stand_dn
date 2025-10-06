#include "include/instrument/instrument.h"

Instrument::Instrument(QPointer<Connection> &connection) : connection_(connection)
{
    qDebug() << "Instrument()";
}

Instrument::~Instrument()
{
    if (connection_) {
        delete connection_;
    }
    qDebug() << "~Instrument()";
}

int Instrument::setFreqArray(double *, int *, const int)
{
    return 0;
}

int Instrument::setDataMem()
{
    return 0;
}

int Instrument::setRFKhz(const int &rf)
{
    Q_UNUSED(rf) // Параметр rf помечается как неиспользуемый
    return 0;
}

int Instrument::turnAverage(const SwitchType &switcher)
{
    Q_UNUSED(switcher) // Параметр switcher помечается как неиспользуемый
    return 0;
}



//double *Instrument::getFreqArray()
//{
//    double *ptr = nullptr;
//    return ptr;
//}

int Instrument::getPower(double **, const int &)
{
    return 0;
}

int Instrument::getFreqArraySize()
{
    return 0;
}







double Instrument::getRFKhz()
{
    return 0.0;
}
