#ifndef TASKCONTROLDN_H
#define TASKCONTROLDN_H

#include "taskAdjustmentDN.h"

class TaskControlDn : public TaskAdjustmentDN
{
public:
    TaskControlDn( Drive *drive, Instrument *instrument, WaveguideSwitch *waveguideSwitch, ReportDn *report, QString id );

private:
    void correctBeamWidth(DataDnReport *data);
};

#endif // TASKCONTROLDN_H
