#include "include/data/dataDnReport.h"

DataDnReport::DataDnReport(const int &freqSize) : freqSize(freqSize)
{
    freq = new double[this->freqSize];
    gain = new double[this->freqSize];
    deviation = new double[this->freqSize];
    beamWidth = new double[this->freqSize];
    sidelobeLevel = new double[this->freqSize];

    limits = new Lim;
    estimations = new Estim;
}

DataDnReport::~DataDnReport()
{
    delete limits;
    delete estimations;

    delete [] freq;
    delete [] gain;
    delete [] deviation;
    delete [] beamWidth;
    delete [] sidelobeLevel;
}
