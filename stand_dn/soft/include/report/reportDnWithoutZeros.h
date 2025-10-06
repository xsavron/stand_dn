#ifndef REPORTDNWITHOUTZEROS_H
#define REPORTDNWITHOUTZEROS_H

#include "include/report/reportDn.h"

class reportDnWithoutZeros : public ReportDn
{

public:
    reportDnWithoutZeros(const QString & description, const QString & driverSerialNumber, const QString & remark);
    virtual ~reportDnWithoutZeros();

private:
    void setTable_(const DataDnReport *dataTable);
};

#endif // REPORTDNWITHOUTZEROS_H
