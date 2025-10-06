#ifndef REPORTDNCOMPLETE_H
#define REPORTDNCOMPLETE_H

#include "include/report/reportDn.h"

class ReportDnComplete : public ReportDn
{

public:
    ReportDnComplete(const QString & description, const QString & driverSerialNumber, const QString & remark);
    virtual ~ReportDnComplete();

private:
    void setTable_(const DataDnReport *dataTable);
};

#endif // REPORTDNCOMPLETE_H
