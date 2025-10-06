#ifndef REPORTDN_H
#define REPORTDN_H

#include <QObject>
#include <ActiveQt/QAxWidget>
#include <QAxObject>
#include <windows.h> // ::CoInitialize
#include <QFile>
#include <QUrl>
#include <QDateTime>
#include "include/data/dataDnPlot.h"
#include "include/data/dataDnReport.h"
#include "include/report/graph.h"

class ReportDn : public QObject
{
    Q_OBJECT

public:
    ReportDn(const QString & description, const QString & driverSerialNumber, const QString & remark);
    virtual ~ReportDn();
    void Create(DataDnPlot *dataGraphAzim, DataDnPlot *dataGraphTilt,
                const DataDnReport *dataTableAzim, const DataDnReport *dataTableTilt);

signals:
    void drawGraphic(DataDnPlot*);

protected:
    QString description_;
    QString driverSerialNumber_;
    QString remark_;

    void setStyles_();
    void setObjectDescription_();
    virtual void setTable_(const DataDnReport *dataTable) = 0;
    void setCell_(const int row, const int column, const QString text, const QString style);
    void setEstCell_(const int row, const int column, const bool estimate, const QString style);

    QString toAngMinSec_(const double &angDeg);
    QString sign_(const double &angDeg);

    QAxObject *msWord_;
    QAxObject *doc_;
    QAxObject *para_;
    QAxObject *table_;

    Graph *graph_;
    DataDnReport *tableAzim_;

    QString nbsp = QString(QChar(0x00A0)); // Неразрывный пробел
};

#endif // REPORTDN_H
