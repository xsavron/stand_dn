#include "include/drive/drive.h"

Drive::Drive(QPointer<Connection> &connection) : connection_(connection)
{
    qDebug() << "Drive()";
}

Drive::~Drive()
{
    if (connection_) {
        delete connection_;
    }
    qDebug() << "~Drive()";
}

QString Drive::crc32coder(QString codeStr)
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

double Drive::toDegree(const double &inRaw)
{
    return inRaw * code2deg_factor_;
}

int Drive::toRaw(const double &inDegree)
{
    return int( round(inDegree * deg2code_factor_) );
}

// Переопределяемые методы

void Drive::getRawCenter(int &, int &)
{
    qDebug () << fail_msg_ << "getRawCenter()";
}

void Drive::saveRawCenter(const int &, const int &)
{
    qDebug ()  << fail_msg_ << "saveRawCenter()";
}

bool Drive::test()
{
    qDebug () << fail_msg_ << "test()";
    return false;
}

void Drive::setGetPosition(const double &, const double &, double &, double &)
{
    qDebug ()  << fail_msg_ << "setGetPosition(double,double,double,double)";
}

void Drive::setPosition(const double, const double)
{
    qDebug () << fail_msg_ << "setPosition()";
}

double Drive::getPower()
{
    qDebug () << fail_msg_ << "getPower()";
    return 0.0;
}

void Drive::getUnitSigns(int &, int &)
{
    qDebug () << fail_msg_ << "getUnitSigns( int, int )";
}



int Drive::get_center_freq()
{
    qDebug () << fail_msg_ << "get_center_freq()";
    return 0;
}
