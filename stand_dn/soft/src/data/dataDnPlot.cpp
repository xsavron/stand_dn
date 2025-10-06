#include "include/data/dataDnPlot.h"

DataDnPlot::DataDnPlot()
{}

DataDnPlot::~DataDnPlot()
{}

void DataDnPlot::setArrays(const double *freq, const double *angle, const double * const *power,
                           const int &freqSize, const int &angleSize)
{
    this->freq = freq;
    this->angle = angle;
    this->power = power;
    this->freqSize = freqSize;
    this->angleSize = angleSize;
}

void DataDnPlot::setGraphData(const QString &file, const QString &title, const QString &xLabel)
{
    this->file = file;
    this->title = title;
    this->xLabel = xLabel;
}
