#ifndef CFG_TASKS_H
#define CFG_TASKS_H

#include <QString>
#include <QList>

namespace cfg
{

QList<QString> dna;
QList<QString> zeros;

void set_tasks()
{
    QString blank = "";

    dna.append(blank);
    dna.append("Настройка характеристик диаграммы направленности");
    dna.append("Проверка характеристик диаграммы направленности");

    zeros.append(blank);
    zeros.append("Настройка нулей антенны радиолокатора");
    zeros.append("Проверка нулей антенны радиолокатора");
}

}

#endif // CFG_TASKS_H
