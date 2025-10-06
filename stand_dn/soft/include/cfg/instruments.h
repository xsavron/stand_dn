#ifndef CFG_INSTRUMENTS_H
#define CFG_INSTRUMENTS_H

#include <QString>
#include <QList>

namespace cfg
{

QList<QString> instruments;

void set_instruments()
{
    QString blank = "";

    instruments.append(blank);
    instruments.append("ZVL-13:   Векторный анализатор цепей");
    instruments.append("SMB-100A: Генератор сигналов");
}

}

#endif // CFG_INSTRUMENTS_H
