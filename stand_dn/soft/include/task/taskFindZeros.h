#ifndef TASKFINDZEROS_H
#define TASKFINDZEROS_H

#include "include/task/task.h"

class TaskFindZeros : public Task
{
public:
    TaskFindZeros(Driver *driver, Instrument *instrument);
    ~TaskFindZeros();

protected:
    int execute_();
    void run_();
    int azimNewRawCenter_, tiltNewRawCenter_; // Новое положение центральной точки (по датчикам углов)

private:
    int azimRawCenter_, tiltRawCenter_; // Положение центральной точки (по датчикам углов)
    double azimNewDegCenter_, tiltNewDegCenter_; // Новое положение центральной точки (в градусах)

    int azimSize_, tiltSize_; // Размеры массивов
    double *azimDegGet_, *tiltDegGet_; // Массивы принятых углов
    double *azimDegSet_, *tiltDegSet_;

    double *azimPower_; // Массив уровней мощности при проходе по азимуту
    double *tiltPower_; // Массив уровней мощности при проходе по наклону

    int kAvrgPower_; // Количество усредняемых значений уровня мощности
    int repeatingNumber_; // Количество повторений задачи

    void createAzimArrays(const QString &direction, const double &azimDegDiviation, const double &azimDegStep);
    void createTiltArrays(const QString &direction, const double &tiltDegDiviation, const double &tiltDegStep);

    void deleteAzimArrays();
    void deleteTiltArrays();

    void scanAzim();
    void scanTilt();

    double interp(const double& y, const double& x0, const double& y0, const double& x1, const double& y1);
    double calcNewCenter(double *inDeg, double *powerArray, const int size);

    void findFrequency( const int &center_freq_mhz );
};

#endif // TASKFINDZEROS_H
