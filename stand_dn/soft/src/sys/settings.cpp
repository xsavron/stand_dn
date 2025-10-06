#include "include/sys/settings.h"
#include <QSettings>
#include <QDebug>
#include <QMetaEnum>
#include <QMetaObject>

namespace sys
{

namespace settings
{
    namespace
    {
        QString path_settings_ = "ini/settings.ini";

        QVariant get_host_def_val(const Host_key &key)
        {
            QVariant def;

            switch (key)
            {
            case Host_key::host_zvl_13:
                def = "172.30.1.1:5025";
                break;
            case Host_key::host_smb_100a:
                def = "172.30.1.2:5025";
                break;
            }
            return def;
        }

        QVariant get_driver_def_val(const Driver_name &drv, const Driver_key &key)
        {
            QVariant def;

            switch (drv)
            {
            case Driver_name::_A813M:
                switch (key)
                {
                case Driver_key::freq:
                    def = 9350;
                    break;
                case Driver_key::litera:
                    def = "21 21";
                    break;
                }
                break;
            case Driver_name::_1A813M:
                switch (key)
                {
                case Driver_key::freq:
                    def = 9350;
                    break;
                case Driver_key::litera:
                    def = "21 21";
                    break;
                }
                break;
            case Driver_name::_2A813M:
                switch (key)
                {
                case Driver_key::freq:
                    def = 9365;
                    break;
                case Driver_key::litera:
                    def = "6 6";
                    break;
                }
                break;
            case Driver_name::_A813SV:
                switch (key)
                {
                case Driver_key::freq:
                    def = 9350;
                    break;
                case Driver_key::litera:
                    def = "21 21 21 21";
                    break;
                }
                break;
            case Driver_name::_1A813SV:
                switch (key)
                {
                case Driver_key::freq:
                    def = 9350;
                    break;
                case Driver_key::litera:
                    def = "21 21 21 21";
                    break;
                }
                break;
            default:
                return 0;
            }
            return def;
        }


        // private funcs ---------------------------------------------

        void save_value(const QString &group, const QString &var, const QVariant &value)
        {
            QSettings *settings = new QSettings( path_settings_, QSettings::IniFormat );
            settings->beginGroup( group );
            settings->setValue( var, value );
            settings->endGroup();
            delete settings;
        }

        QVariant get_value(const QString &group, const QString &var, const QVariant &def_value)
        {
            QVariant val;
            QSettings *settings = new QSettings( path_settings_, QSettings::IniFormat );

            settings->beginGroup( group );
            val = settings->value( var ); // get value

            if ( !val.isValid() )
            {
                settings->setValue( var, def_value ); // set defualt value
                val = settings->value( var ); // get value again
            }
            settings->endGroup();
            delete settings;

            return val;
        }

        template <typename T>
        QString enum2string(const T& en)
        {
            const QMetaEnum meta = QMetaEnum::fromType<T>();
            QString str = QString::fromLatin1(meta.valueToKey( en ));
            return str;
        }

        template <typename group_t, typename key_t>
        void write_value(group_t group, key_t key, const QVariant& value)
        {
            const QString group_name = enum2string<group_t>( group );
            const QString key_name = enum2string<key_t>( key );
            save_value( group_name, key_name, value );
        }

        template <typename group_t, typename key_t>
        QVariant read_value(group_t group, key_t key, const QVariant &def_value)
        {
            const QString group_name = enum2string<group_t>( group );
            const QString key_name = enum2string<key_t>( key );
            return get_value( group_name, key_name, def_value );
        }

        // void apply_example()
        // {
        //     int idx=3;
        //     const Driver_name var = static_cast<const Driver_name>(idx);

        //     int freq = read_value( var, Driver_key::freq, 9360 ).toInt();
        //     QString litera = read_value( var, Driver_key::litera, "25 25 25 25" ).toString();

        //     std::cout << " get_value(var, Driver_key::freq)=" << freq
        //               << " get_value(var, Driver_key::litera)=" << litera.toStdString()
        //               << std::endl;

        //     write_value( var, Driver_key::freq, 9345 );
        //     write_value( var, Driver_key::litera, "23 23" );
        //     // write_value(Driver_name::_1A813M, Driver_key::freq, 9345);
        //     // write_value(Driver_name::_1A813M, Driver_key::litera, "23 23");
        // }
    }

    // public funcs ---------------------------------------------

    // Hosts -----------------------

    void save_host_zvl_13(const QString &host)
    {
        write_value<Host_name, Host_key>( Host_name::Hosts, Host_key::host_zvl_13, host );
    }

    QString get_host_zvl_13()
    {
        QVariant def = get_host_def_val( Host_key::host_zvl_13 );
        return read_value<Host_name, Host_key>( Host_name::Hosts, Host_key::host_zvl_13, def ).toString();
    }

    void save_host_smb_100a(const QString &host)
    {
        write_value<Host_name, Host_key>( Host_name::Hosts, Host_key::host_smb_100a, host );
    }

    QString get_host_smb_100a()
    {
        QVariant def = get_host_def_val( Host_key::host_smb_100a );
        return read_value<Host_name, Host_key>( Host_name::Hosts, Host_key::host_smb_100a, def ).toString();
    }

    // Drivers -----------------------

    void save_driver_freq(const Driver_name &drv, const int &freq)
    {
        write_value<Driver_name, Driver_key>( drv, Driver_key::freq, freq );
    }

    int get_driver_freq(const Driver_name &drv)
    {
        QVariant def = get_driver_def_val( drv, Driver_key::freq );
        return read_value<Driver_name, Driver_key>( drv, Driver_key::freq, def ).toInt();
    }

    void save_driver_litera(const Driver_name &drv, const QString &litera)
    {
        write_value<Driver_name, Driver_key>( drv, Driver_key::litera, litera );
    }

    QString get_driver_litera(const Driver_name &drv)
    {
        QVariant def = get_driver_def_val( drv, Driver_key::litera );
        return read_value<Driver_name, Driver_key>( drv, Driver_key::litera, def ).toString();
    }

}

}
