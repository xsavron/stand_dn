#include "include/driver/kontur_a813.h"

Kontur_A813::Kontur_A813(QPointer<Connection> &connection) : Driver(connection)
{
    qDebug() << "Kontur_A813()";
}

Kontur_A813::~Kontur_A813()
{    
    //if (connection_) { delete connection_; }
    qDebug() << "~Kontur_A813()";
}

void Kontur_A813::setGetPosition(const double &azimInDeg, const double &tiltInDeg, double &azimOutDeg, double &tiltOutDeg)
{
    double azimOutPrevDeg, tiltOutPrevDeg;

    int i =0; // Обнуленииие счетчика циклов
    azimOutDeg = NAN;
    tiltOutDeg = NAN;

    do {
        i++; // Инкрементация счетчика запросов к приводу встать в заданное положение

        azimOutPrevDeg = azimOutDeg; // Текущее положение помечается как предыдущее
        tiltOutPrevDeg = tiltOutDeg;

        connection_->ioData(azimInDeg, tiltInDeg, azimOutDeg, tiltOutDeg); // Запрос на изменение положения
        //qDebug() << "i:" << i << " azimOutDeg:" << azimOutDeg << " azimOutDegPrev:" << azimOutDegPrev << " tiltOutDeg:" << tiltOutDeg << " tiltOutDegPrev:" << tiltOutDegPrev ;
    }
    // Цикл повторяется до тех пор, пока текущее положение отличается от предыдущего
    // и количество запросов меньше 100 и заданное положение отличается от текущего меньше чем на 0.25 градуса
    while ( i<100 && ( (azimOutDeg != azimOutPrevDeg) || (tiltOutDeg != tiltOutPrevDeg) || ( fabs(azimInDeg - azimOutDeg) > 0.25 ) || ( fabs(tiltInDeg - tiltOutDeg) > 0.25 ) ) );

    qDebug().nospace() << "fabs({azimInDeg = " << azimInDeg << "} - {azimOutDeg = " << azimOutDeg << "}) = "
             << fabs(azimInDeg - azimOutDeg)
             << ", fabs({tiltInDeg = " << tiltInDeg << "} - {tiltOutDeg = " << tiltOutDeg << "}) = "
             << fabs(tiltInDeg - tiltOutDeg);
}

void Kontur_A813::setPosition(const double azimInDeg, const double tiltInDeg)
{
    double azimOutDeg, tiltOutDeg;
    setGetPosition(azimInDeg, tiltInDeg, azimOutDeg, tiltOutDeg); // Запрос на изменение положения
}

QString Kontur_A813::getSerial()
{
    QString serialNumber;
    double azimDeg = 0.0;
    double tiltDeg = 0.0;
    double azimOut, tiltOut;
    connection_->ioData(azimDeg, tiltDeg, azimOut, tiltOut);

    qDebug().nospace() << "Kontur_A813::getSerial (pseudo request). " << "azimOut = " << azimOut << ", tiltOut = " << tiltOut;

    if ( std::isnan(azimOut) && std::isnan(tiltOut) ) {
        serialNumber = "null";
    }
    else {
        serialNumber = "";
    }
    return serialNumber;
}

bool Kontur_A813::checkConnection()
{
    if (connection_->isConnected() && getSerial() != "null") { // Если привод ответил на запрос, то ...
        return true;
    }
    else { // ... иначе
        return false;
    }
}
