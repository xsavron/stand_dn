#include "include/driver/kontur_a813m.h"
#include "include/sys/settings.h"

Kontur_A813M::Kontur_A813M(QPointer<Connection> &connection)   : Driver(connection)
{
    qDebug() << "Kontur_A813M()";
    get_settings();

    if (checkConnection() == true)
    {
        // Загрузка настроек привода
        connection_->io("dbg.mode standby");
        connection_->io("tr.freq " + litera_);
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
    //delete connection_;
    qDebug() << "~Kontur_A813M()";
}

void Kontur_A813M::get_settings()
{
    using namespace sys::settings;
    center_freq_ = get_driver_freq( Driver_name::_A813M );
    litera_ = get_driver_litera( Driver_name::_A813M );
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

void Kontur_A813M::getRawCenter(int &azimRawCenter, int &tiltRawCenter)
{
    azimRawCenter = (connection_->io("ant.azim.center")).toInt();  // Считывание нулей из ПЗУ
    tiltRawCenter = (connection_->io("ant.tilt.center")).toInt();
}

void Kontur_A813M::saveRawCenter(const int &azimNewRawCenter, const int &tiltNewRawCenter)
{
    connection_->io("load factory"); // Сброс всех настроек
    connection_->io("ant.azim.center " + QString::number(azimNewRawCenter)); // Запись новых нулей
    connection_->io("ant.tilt.center "+ QString::number(tiltNewRawCenter));
    connection_->io("save factory"); // Сохранение изменений в ПЗУ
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

double Kontur_A813M::getPower()
{
    return (connection_->io("tr.meas.power")).toDouble();
}

double Kontur_A813M::toDegree(const double &inRaw)
{
    return inRaw * 360.0/4096.0;
}

int Kontur_A813M::toRaw(const double &inDegree)
{
    return int( round(inDegree * 4096.0/360.0) );
}
