#ifndef DATADNREPORT_H
#define DATADNREPORT_H

#include <QString>

class DataDnReport
{
private:
    struct Lim
    {
        double gain;
        double deviation;
        double beamWidth;
        double sidelobeLevel;
    };

    struct Estim
    {
        bool gain;
        bool deviation;
        bool beamWidth;
        bool sidelobeLevel;
    };

public:
    DataDnReport(const int &freqSize);
    ~DataDnReport();

    int freqSize;

    // Описание объекта проверки
    QString objectDescription = "";

    // Массивы
    double *freq;
    double *gain;
    double *deviation;
    double *beamWidth;
    double *sidelobeLevel;

    // Указатели на экстремальные элементы массивов
    double *gainMin;
    double *deviationMax;
    double *beamWidthMax;
    double *sidelobeLevelMax;

    // Структуры
    struct Lim *limits;
    struct Estim *estimations;
};

#endif // DATADNREPORT_H
