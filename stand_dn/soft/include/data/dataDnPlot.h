#ifndef DATADNPLOT_H
#define DATADNPLOT_H

#include <QString>
#include <QDebug>
#include <QFile>

class DataDnPlot
{
public:
    DataDnPlot();
    ~DataDnPlot();

    void setArrays(const double *freq, const double *angle, const double * const *power,
                   const int &freqSize, const int &angleSize);

    void setGraphData(const QString &file, const QString &title, const QString &xLabel);

    QString title; // Заголовок графика
    QString xLabel; // Подпись оси X графика
    QString file; // Файл графика

    const double *freq; // Массив частот freq[freqSize]
    const double *angle; // Массив углов angle[angleSize]
    const double* const *power; // Массив мощностей power[freqSize][angleSize]

    int freqSize; // Количество рабочих частот
    int angleSize; // Количество углов в полном скане
};

#endif // DATADNPLOT_H
