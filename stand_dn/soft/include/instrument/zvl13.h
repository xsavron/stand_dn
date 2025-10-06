#ifndef ZVL13_H
#define ZVL13_H

#include "include/instrument/instrument.h"

class ZVL13 : public Instrument
{
public:
    ZVL13(QPointer<Connection> &connection);
    ~ZVL13();

private:
    int checkConnection();
    int preSet();
    int finalSet();

    int setFreqArray(double *freqArray, int *freqIndex, const int size); // Установка массивов рабочих частот
    int setDataMem();
    int sendMarkers_();
    int turnAverage(const SwitchType &switcher);

//    double *getFreqArray();
    int getPower(double **power, const int &angIndex);
    int getFreqArraySize();

    struct Settings;
    Settings *settings_; // Установки анализатора цепей
    double *freqArray_;
    int *freqIndex_;
    int freqArraySize_;
};

struct ZVL13::Settings
{
    // Основные настройки
    QString sParam; // S-параметр
    double centerFreq; // Центральная частота
    double spanFreq; // Диапазон частот
    double power; // Уровень излучаемой мощности
    int numberOfPoints; // Количество точек в развёртке
    double bandWidth; // Полоса фильтра ПЧ
    int avrgFactor; // Количество усредняемых отсчетов

    // Настройки временного фильтра
    QString xAxis; // Единицы измерения во временной области
    double centerDist; // Центральная дистанция
    double spanDist; // Диапазон дистанций
    QString typeOfFilter; // Тип временного фильтра

    // Настройки отображения оси уровней мощности
    double topScreenPowerLevel; // Верхний отобажаемый уровень
    double bottomScreenPowerLevel; // Нижний отобажаемый уровень

    void setParams();
};

#endif // ZVL13_H
