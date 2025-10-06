#ifndef TASKADJUSTMENTDN_H
#define TASKADJUSTMENTDN_H

#include "include/task/task.h"
#include "include/data/dataDnReport.h"
#include "include/switch/waveguideSwitch.h"
#include "include/report/reportDn.h"
#include <QFile>
#include "include/instrument/instrument.h"
#include <functional>
#include <QSettings>
using namespace std::placeholders;

class TaskAdjustmentDN : public Task
{
public:
    TaskAdjustmentDN(Driver *driver, Instrument *instrument, WaveguideSwitch *waveguideSwitch, ReportDn *report, QString id);
    ~TaskAdjustmentDN();

protected:
    std::function<void(DataDnReport*)> f_correctBeamWidth_;

    int execute_();

    // Установка массива рабочих частот
    void setFreqAndPowlossArrays();
    // Выбор ограничений из списка
    void findLimits();
    // Установка конкретных ограничений для текущей задачи
    void setLimits(const double gain, const double deviationAzim, const double beamWidthAzim, const double sidelobeLevelAzim,
                   const double deviationTilt, const double beamWidthTilt, const double sidelobeLevelTilt);
    // Заполнение массива углов азимута
    void setAnglesArray_(const double &halfSpanFull, const double &stepRough,
            const double &halfSpanFine, const double &stepFine, double *&angles, int &angleSize);
    int gainCalibration();
    int getPowerRupor();
    int scanAzim();
    int scanTilt();
    void compensationOfLosses(const double &powerLosses, double *powerArray, const double &powerRupor, const int &size); // Компенсация потерь мощности
    void processing(double *angles, double **power, const int &powerSize, DataDnReport *data);
    void correctBeamWidth(DataDnReport *data);
    void normalizationPower(double **powerArray, const int &FreqSize, const int &AngSize);    

    double interp(const double& y, const double& x0, const double& y0, const double& x1, const double& y1);
    void findGain(const double &gainRupor, double *powerArray, const int &size, double &gain); // Коэффициент усиления
    void findCenterDeviationAndBeamWidth(const double *angles, double *powerArray, const int &size, double &deviation, double &beamWidth);
    void findCenterDeviation(double *angles, double *powerArray, const int &size, double &deviation); // Отклонение от 0
    void findBeamWidth(double *angles, double *powerArray, const int &size, double &beamWidth); // Ширина главного лепестка ДН
    void findSidelobeLevel_(double *angles, double *powerArray, const int &size, double &sidelobeLevel); // Уровень боковых лепестков

    QString id_;
    QString config_;
    int reportType_;

    int azimSize_; // Количество шагов в полном скане по азимуту
    int tiltSize_; // Количество шагов в полном скане по наклону
    int freqSize_; // Количество рабочих частот

    double *freq_; // Массив заданных частот
    int *freqIndex_; // Массив индексов заданных частот

    // Массивы задаваемых углов, в градусах
    double *azimSetDeg_, *tiltSetDeg_;
    // Массивы углов, принимаемых от датчиков, в градусах
    double *azimGetDeg_, *tiltGetDeg_;

    double **powerRupor_;
    double **powerAzim_; // Массив уровней мощности при сканировании по азимуту
    double **powerTilt_; // Массив уровней мощности при сканировании по наклону

    double *powerLosses_;    
    double gainRupor_;

    DataDnPlot *dataGraphAzim_;
    DataDnPlot *dataGraphTilt_;
    DataDnReport *dataReportAzim_;
    DataDnReport *dataReportTilt_;
    WaveguideSwitch *waveguideSwitch_;
    ReportDn *report_;

private:
    enum scan_plane_t : uint8_t
    { azim = 0, tilt };

    enum Status_t {isFailed = 0, isOk};
    Status_t statusInstrument, statusDriver;

    int (TaskAdjustmentDN::*pm)();

    int *ppm;

    template<typename Func, Func* func, typename... Args>
    void FuncShell(Args... args)
    {
       int k = func(args...);
       Q_UNUSED(k);
    }


    template<typename T,  typename... Args>
    void FuncShell_(T& t, int (T::*f)(Args... args) )
    {
        (t.*f)();
    }



    void write_dn_data_file(const scan_plane_t &plan, double *angles, double **power, const int &powerSize, DataDnReport *data);
};

#endif // TASKADJUSTMENTDN_H
