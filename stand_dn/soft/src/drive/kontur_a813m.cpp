#include "include/drive/kontur_a813m.h"

Kontur_A813M::Kontur_A813M(QPointer<Connection> &connection)   : Drive(connection)
{
    qDebug() << "Kontur_A813M()";

    if (checkConnection() == true)
    {
        // Загрузка настроек привода
        connection_->io("dbg.mode standby");
        connection_->io("anc.level 0");
    }
}

Kontur_A813M::~Kontur_A813M()
{
    if (checkConnection() == true) {
        // Сброс несохранённых параметров
        connection_->io("load");
        connection_->io("su.exit");
    }
    qDebug() << "~Kontur_A813M()";
}

QString Kontur_A813M::getSerial()
{
    return connection_->io("serial");
}

bool Kontur_A813M::checkConnection()
{
    QString serialNumber = "";
    serialNumber = getSerial();
    if (connection_->isConnected() && serialNumber != "") { // Если привод ответил на запрос, то ...
        if ( serialNumber != "000000" )
            connection_->io( "su " + crc32coder( serialNumber + "kontur-10m" ) );
        return true;
    }
    else { // ... иначе
        return false;
    }
}

void Kontur_A813M::setGetPosition(const double &azimInDeg, const double &tiltInDeg, double &azimOutDeg, double &tiltOutDeg)
{
    double azimOutPrevDeg, tiltOutPrevDeg;

    int i =0; // Обнуленииие счетчика циклов
    azimOutDeg = NAN;
    tiltOutDeg = NAN;

    do {
        i++; // Инкрементация счетчика

        azimOutPrevDeg = azimOutDeg; // Текущее положение помечается как предыдущее
        tiltOutPrevDeg = tiltOutDeg;

        connection_->io("ant.hold.az " + QString::number(azimInDeg)); // Запрос на изменение положения
        connection_->io("ant.hold.tl " + QString::number(tiltInDeg));

        azimOutDeg = (connection_->io("ant.azim.deg")).toDouble();  // Считывание текущего положения
        tiltOutDeg = (connection_->io("ant.tilt.deg")).toDouble();
    }
    // Цикл повторяется до тех пор, пока текущее положение отличается от предыдущего
    // и количество запросов меньше 100 и заданное положение отличается от текущего меньше чем на 0.15 градуса
    while ( i<100 && ( (azimOutDeg != azimOutPrevDeg) || (tiltOutDeg != tiltOutPrevDeg) || ( fabs(azimInDeg - azimOutDeg) > 0.15 ) || ( fabs(tiltInDeg - tiltOutDeg) > 0.15 ) ) );

    qDebug() << "fabs( {azimInDeg = " << azimInDeg << "} - {azimOutDeg = " << azimOutDeg << "} ) = "
             << fabs(azimInDeg - azimOutDeg)
             << "fabs( {tiltInDeg = " << tiltInDeg << "} - {tiltOutDeg = " << tiltOutDeg << "}) = "
             << fabs(tiltInDeg - tiltOutDeg);
}

void Kontur_A813M::setPosition(const double azimInDeg, const double tiltInDeg)
{
    double azimOutDeg, tiltOutDeg;  // Вспомогательные параметры
    setGetPosition(azimInDeg, tiltInDeg, azimOutDeg, tiltOutDeg); // Запрос на изменение положения
}
