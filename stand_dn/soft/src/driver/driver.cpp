#include "include/driver/driver.h"

Driver::Driver(QPointer<Connection> &connection) : connection_(connection)
{
    qDebug() << "Driver()";
}

Driver::~Driver()
{
    if (connection_) {
        delete connection_;
    }
    qDebug() << "~Driver()";
}

QString Driver::crc32coder(QString codeStr)
{ //"1B851995" = crc32coder("Hello world!");
    int len = codeStr.length();
    QByteArray byteArray =codeStr.toLocal8Bit();
    unsigned char* buf = reinterpret_cast<unsigned char *>( byteArray.data() );

    uint32_t crc_table[256];
    uint32_t crc; int i, j;

    for (i = 0; i < 256; i++) {
        crc = i;
        for (j = 0; j < 8; j++)
            crc = crc & 1 ? (crc >> 1) ^ 0xEDB88320UL : crc >> 1;

        crc_table[i] = crc;
    }

    crc = 0xFFFFFFFFUL;
    while (len--)
        crc = crc_table[(crc ^ *buf++) & 0xFF] ^ (crc >> 8);

    //qDebug() << QString("%1").arg( crc ^ 0xFFFFFFFFUL, 8, 16, QChar('0') );
    return  QString("%1").arg( crc ^ 0xFFFFFFFFUL, 8, 16, QChar('0') );
}

// Методы, реализованные не во всех классах-наследниках
void Driver::getRawCenter(int &, int &)
{
    qDebug () << "Driver->getRawCenter() fail";
}

void Driver::saveRawCenter(const int &, const int &)
{
    qDebug () << "Driver->saveRawCenter() fail";
}

bool Driver::test()
{
    qDebug () << "Driver->test() fail";
    return false;
}

void Driver::setGetPosition(const double &, const double &, double &, double &)
{
    qDebug () << "Driver->setGetPosition(double,double,double,double) fail";
}

void Driver::setPosition(const double, const double)
{
    qDebug () << "Driver->setPosition() fail";
}

double Driver::getPower()
{
    qDebug () << "Driver->getPower() fail";
    return 0.0;
}

void Driver::getUnitSigns(int &, int &)
{
    qDebug () << "Driver->getUnitSigns( int, int ) fail";
}

double Driver::toDegree(const double &)
{
    qDebug () << "Driver->toDegree() fail";
    return 0.0;
}

int Driver::toRaw(const double &)
{
    qDebug () << "Driver->toRaw() fail";
    return 0;
}

int Driver::get_center_freq()
{
    qDebug () << "Driver->get_center_freq() fail";
    return 0;
}
