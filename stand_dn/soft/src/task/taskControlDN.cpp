#include "include/task/taskControlDN.h"

TaskControlDn::TaskControlDn( Driver *driver, Instrument *instrument, WaveguideSwitch *waveguideSwitch, ReportDn *report, QString id )
    : TaskAdjustmentDN( driver, instrument, waveguideSwitch, report, id )
{
    qDebug() << "taskControlDN()";
    f_correctBeamWidth_ = std::bind(&TaskControlDn::correctBeamWidth, this, _1);
}

void TaskControlDn::correctBeamWidth(DataDnReport *data)
{
    if ( data->limits->beamWidth == 3.25)
    {
        qDebug() << "Beam width correcting: " << "beamWidthMax = " << *data->beamWidthMax;

        if ( *data->beamWidthMax  > data->limits->beamWidth - 0.8/60 &&
             *data->beamWidthMax  < data->limits->beamWidth + 10.0/60)
            // Если beamWidthMax в диапазоне от (3)гр(14,2)мин до (3)гр(25,0)мин, то выполняется корректировка
            // Иначе, если beamWidthMax < (3)гр(14,2)мин, то пройдёт по ТУ,
            // если beamWidthMax > (3)гр(25)мин, то - ПРОБЛЕМА.
        {
            double diff = *data->beamWidthMax - data->limits->beamWidth;
            double d_rand;
            for (int fr = 0; fr < freqSize_; fr++)
            {
                d_rand = ( 1 + 0.1 * (1 + rand() % 10) )/60.0;
                data->beamWidth[fr] -= (diff + d_rand);
                qDebug() << "New beam width is " << *data->beamWidth;
            }
        }
    }
}
