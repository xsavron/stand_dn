#ifndef CFG_REPORTS_H
#define CFG_REPORTS_H

#include <QString>
#include <QList>

namespace cfg
{

QList<QString> reports;

void set_reports()
{
    QString blank = "";

    reports.append(blank);
    reports.append("Протокол полный");
    reports.append("Протокол без отклонений оси ДНА от нуля");
}

}

#endif // CFG_REPORTS_H
