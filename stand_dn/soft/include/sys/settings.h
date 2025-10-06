#ifndef SYS_SETTINGS_H
#define SYS_SETTINGS_H
#include <QString>
#include <QObject>

namespace sys
{

namespace settings
{

Q_NAMESPACE

enum Host_name { Hosts = 0 };
enum Host_key { host_zvl_13 = 0, host_smb_100a };

enum Drive_name { _1A813M = 0, _2A813M, _1A813SV, count };
enum Drive_key { freq = 0, litera };

Q_ENUM_NS(Host_name)
Q_ENUM_NS(Host_key)
Q_ENUM_NS(Drive_name)
Q_ENUM_NS(Drive_key)

void save_host_zvl_13(const QString &host);
QString get_host_zvl_13();

void save_host_smb_100a(const QString &host);
QString get_host_smb_100a();

void save_drive_freq(const Drive_name &drv, const int &freq);
int     get_drive_freq(const Drive_name &drv);

void save_drive_litera(const Drive_name &drv, const QString &litera);
QString get_drive_litera(const Drive_name &drv);

}

}

#endif // SYS_SETTINGS_H
