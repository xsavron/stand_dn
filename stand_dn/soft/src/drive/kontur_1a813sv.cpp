#include "include/drive/kontur_1a813sv.h"
#include "include/sys/settings.h"

Kontur_1A813SV::Kontur_1A813SV(QPointer<Connection> &connection) : Drive(connection)
{
    qDebug() << "Kontur_1A813SV()";
    using namespace sys::settings;

    if (checkConnection() == true)
    {
        // Загрузка настроек привода
        connection_->io("dbg.mode standby");
        connection_->io("tr.freq "
                        + get_drive_litera( Drive_name::_1A813SV ));
        connection_->io("anc.level 0");
        connection_->io("meas.range 255");
    }
}

Kontur_1A813SV::~Kontur_1A813SV()
{
    if (checkConnection() == true) {
        // Сброс несохранённых параметров
        connection_->io("load");
        connection_->io("su.exit");
    }
    qDebug() << "~Kontur_1A813SV()";
}

QString Kontur_1A813SV::getSerial()
{
    return connection_->io("serial");
}

bool Kontur_1A813SV::checkConnection()
{
    QString serialNumber = "";
    serialNumber = getSerial();
    if (connection_->isConnected() && serialNumber != "") { // Если привод ответил на запрос, то ...
        if ( serialNumber != "000000" && serialNumber != "00000" )
            connection_->io( "su " + crc32coder( serialNumber + "kontur-10sv" ) );
        return true;
    }
    else { // ... иначе
        return false;
    }
}

void Kontur_1A813SV::getRawCenter(int &azimRawCenter, int &tiltRawCenter)
{
    azimRawCenter = (connection_->io("ant.azim.center")).toInt();  // Считывание нулей из ПЗУ
    tiltRawCenter = (connection_->io("ant.tilt.center")).toInt();
}

void Kontur_1A813SV::getUnitSigns(int & signAzim, int &signTilt)
{
    QString unit  =  connection_->io("unit");

    if ( unit == "1")
    {
        signAzim = -1;
        signTilt = -1;
        qDebug() << "Unit 2 is detected";
    }
    else
    {
        signAzim = 1;
        signTilt = 1;
        qDebug() << "Unit 1 is detected";
    }
}

void Kontur_1A813SV::saveRawCenter(const int &azimNewRawCenter, const int &tiltNewRawCenter)
{
    connection_->io("load"); // Сброс всех настроек
    connection_->io("ant.azim.center " + QString::number(azimNewRawCenter)); // Запись новых нулей
    connection_->io("ant.tilt.center "+ QString::number(tiltNewRawCenter));
    connection_->io("save"); // Сохранение изменений в ПЗУ
}

bool Kontur_1A813SV::test()
{
    connection_->io("load factory"); // Сброс всех настроек
    connection_->io("dbg.mode test"); // Запуск теста
    while (connection_->io("test.result") == "-") { // Проверка конца теста
        Sleep(200);
    }

    bool res = false;
    if (connection_->io("test.result") == "1") {
        res = true;
    }
    connection_->io("dbg.mode standby");
    return res;
}

void Kontur_1A813SV::setGetPosition(const double &azimInDeg, const double &tiltInDeg, double &azimOutDeg, double &tiltOutDeg)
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
    // и количество запросов меньше 100 и заданное положение отличается от текущего меньше чем на 0.2 градуса
    while ( i<100 && ( (azimOutDeg != azimOutPrevDeg) || (tiltOutDeg != tiltOutPrevDeg) || ( fabs(azimInDeg - azimOutDeg) > 0.2 ) || ( fabs(tiltInDeg - tiltOutDeg) > 0.2 ) ) );

    qDebug() << "fabs( {azimInDeg = " << azimInDeg << "} - {azimOutDeg = " << azimOutDeg << "} ) = "
             << fabs(azimInDeg - azimOutDeg)
             << "fabs( {tiltInDeg = " << tiltInDeg << "} - {tiltOutDeg = " << tiltOutDeg << "}) = "
             << fabs(tiltInDeg - tiltOutDeg);
}

void Kontur_1A813SV::setPosition(const double azimInDeg, const double tiltInDeg)
{
    double azimOutDeg, tiltOutDeg;  // Вспомогательные параметры
    setGetPosition(azimInDeg, tiltInDeg, azimOutDeg, tiltOutDeg); // Запрос на изменение положения
}

double Kontur_1A813SV::getPower()
{
    return (connection_->io("meas.power")).toDouble();
}

int Kontur_1A813SV::get_center_freq()
{
    using namespace sys::settings;
    return get_drive_freq( Drive_name::_1A813SV );
}
