#include "include/instrument/zvl13.h"
#include "include/connections/connection.h"

ZVL13::ZVL13(QPointer<Connection> &connection)   : Instrument(connection)
{
    qDebug() << "ZVL13()";
    settings_ = new Settings;
    settings_->setParams();
}

ZVL13::~ZVL13()
{
    delete settings_;
    qDebug() << "~ZVL13()";
}

int ZVL13::checkConnection()
{
    try {
        if ( ! connection_->io("*IDN?").isEmpty() ) { // Если на запрос IDN прибор ответил, то ...
            qDebug() << "ZVL13::checkConnection = true";
            return 1;
        }
        else { // ... иначе
            qDebug() << "ZVL13::checkConnection = false";
            return 0;
        }

    } catch (...) {
        qDebug() << "ZVL13::checkConnection() catch exeption";
        return 0;
    }
}

int ZVL13::preSet()
{
    if ( ! checkConnection() ) {
        return 0;
    }

    try {
        // Сохранение текущих настроек прибора
        connection_->io(":MMEMory:STORe:STATe 1, \'C:\\R_S\\Instr\\user\\Standards\\before_kdn_run.zvl.dfl\'; *WAI"); // Сохранение настроек из промежуточной памяти в файл

        // Установка режима "анализа цепей" текущим
        connection_->io("SYSTem:PRESet:COMPatible NWA; *WAI");
        // Сброс. Соответствует нажатию на кнопку PRE-SET на панели анализатора цепей
        connection_->io("*RST;*CLS; *WAI");
        // Включение отображения кривых (убирается с экрана серое окно "remote control")
        connection_->io(":SYSTEM:DISPLAY:UPDATE ON; *WAI");
        // Установка измеряемого параметра.
        // Измеряемым параметром является модуль комплексного коэффициента
        // передачи S21 при подаче мощности от "PORT1" к "PORT2/RF INPUT"
        // анализатора цепей.
        connection_->io("CALC1:PAR:MEAS 'Trc1' ," + settings_->sParam + "; *WAI");
        // Установка диапазона частот [МГц].
        connection_->io("FREQ:SPAN " + QString::number(settings_->spanFreq) + "MHz; *WAI");
        // Установка центральной частоты [МГц].
        connection_->io("FREQ:CENT " + QString::number(settings_->centerFreq) + "MHz; *WAI");

        // Установка количества точек в отображении развертки [шт].
        connection_->io("SENSe1:SWEep:POINts " + QString::number(settings_->numberOfPoints) + "; *WAI");
        // Установка заданного уровня мощности анализатора цепей [дБм].
        connection_->io("SOURce:POWer " + QString::number(settings_->power) + "dBm; *WAI");
        // Установка полосы измерения (полосы фильтра ПЧ) для одного (каждого)
        // сегмента развертки [КГц].
        connection_->io("BANDwidth " + QString::number(settings_->bandWidth) + "kHz; *WAI");
        // Установка количества усредняемых значений
        connection_->io("SENSe1:AVERage:COUNt " + QString::number(settings_->avrgFactor) + "; *WAI");

        // Временной Фильтр
        // Работа во временной области в единицах дальности
        connection_->io("CALCulate1:TRANsform:TIME:XAXis " + settings_->xAxis + "; *WAI");
        // Центральная дальность фильтра
        connection_->io("CALCulate1:FILTer:GATE:TIME:CENTer " + QString::number(settings_->centerDist) + "; *WAI");
        // Диапазон дальностей фильтра
        connection_->io("CALCulate1:FILTer:GATE:TIME:SPAN " + QString::number(settings_->spanDist) + "; *WAI");
        // Установка режекторного фильтра
        connection_->io("CALCulate1:FILTer:GATE:TIME:TYPE " + settings_->typeOfFilter + "; *WAI");
        // Включение фильтра
        connection_->io("CALCulate1:FILTer:GATE:TIME:STATe ON; *WAI");

        // Настройки отображения по уровню
        connection_->io(":DISPlay:WINDow1:TRACe1:Y:SCALe:TOP " + QString::number(settings_->topScreenPowerLevel) + "DBM; *WAI");
        connection_->io(":DISPlay:WINDow1:TRACe1:Y:SCALe:BOTTom " + QString::number(settings_->bottomScreenPowerLevel) + "DBM; *WAI");

        // Создание массива индексов отсчетов частоты, которые равны частотам freqArray_
        double start = connection_->io("SENS:FREQ:STARt?; *WAI;").toDouble();
        double step = connection_->io("SENSe1:SWEep:STEP?; *WAI;").toDouble();
        for (int i = 0; i < freqArraySize_; i++) {
            freqIndex_[i] = (freqArray_[i]*1000000 - start) / step;
        }

        // Отображение маркеров
        sendMarkers_();

        return 1;
    } catch (...) {
        qDebug() << "ZVL13::preSet() catch exeption";
        return 0;
    }
}

int ZVL13::finalSet()
{
    if ( ! checkConnection() ) {
        return 0;
    }

    try {
        // Вызываются из файла начальные настройки
        connection_->io(":MMEMory:LOAD:STATe 1, \'C:\\R_S\\Instr\\user\\Standards\\before_kdn_run.zvl.dfl\'; *WAI");

        return 1;
    } catch (...) {
        qDebug() << "ZVL13::finalSet() catch exeption";
        return 0;
    }
}

int ZVL13::setFreqArray(double *freqArray, int *freqIndex, const int size)
{
    if ( ! checkConnection() ) {
        return 0;
    }

    try {
        freqArray_ = freqArray;
        freqIndex_ = freqIndex;
        freqArraySize_ = size;

        return 1;
    } catch (...) {
        qDebug() << "ZVL13::setFreqArray() catch exeption";
        return 0;
    }
}


int ZVL13::setDataMem()
{
    if ( ! checkConnection() ) {
        return 0;
    }

    try {
        // Занесение текущей кривой в Data->Mem
        connection_->io("CALC:MATH:MEM; *WAI");
        // Отображение кривой Data->Mem на экране прибора
        connection_->io("DISP:WIND:TRAC2:FEED \"Mem2[Trc1]\"; *WAI");
        // Выбор кривой Data->Mem в качастве текущей
        connection_->io("CALCULATE:PARAMETER:SELECT \"Mem2[Trc1]\"; *WAI");
        // Отображение маркеров
        sendMarkers_();
        // Выбор кривой Trc1 в качастве текущей
        connection_->io("CALCULATE:PARAMETER:SELECT \"Trc1\"; *WAI");

        return 1;
    } catch (...) {
        qDebug() << "ZVL13::setDataMem() catch exeption";
        return 0;
    }
}

int ZVL13::sendMarkers_()
{
    if ( ! checkConnection() ) {
        return 0;
    }

    try {
        for (int i=0; i<freqArraySize_; i++) {
            connection_->io("CALC1:MARK"+ QString::number(i+1) +":STAT ON; *WAI");
            connection_->io("CALC1:MARK"+ QString::number(i+1) +":X "+ QString::number(freqArray_[i]) +"MHz; *WAI");
        }

        return 1;
    } catch (...) {
        qDebug() << "ZVL13::sendMarkers_() catch exeption";
        return 0;
    }
}

int ZVL13::turnAverage(const SwitchType &switcher)
{
    if ( ! checkConnection() ) {
        return 0;
    }

    try {
        switch (switcher) {
            case on:  connection_->io("SENSe1:AVERage ON; *WAI"); break;
            case off:  connection_->io("SENSe1:AVERage OFF; *WAI"); break;
        }

        return 1;
    } catch (...) {
        qDebug() << "ZVL13::turnAverage() catch exeption";
        return 0;
    }
}






//double *ZVL13::getFreqArray()
//{
//    return freqArray_;
//}

int ZVL13::getFreqArraySize()
{
    return freqArraySize_;
}

int ZVL13::getPower(double **power, const int &angIndex)
{
    if ( ! checkConnection() ) {
        return 0;
    }

    try {
        // Считывание текущей кривой мощности из анализатора цепей
        QString str = connection_->io("CALCulate1:DATA? FDATa; *WAI");

        if ( str.isEmpty() ) {
            qDebug() << "ZVL13::getFreqArraySize(), get empty string from instrument";
            return 0;
        }

        // Выделение данных из принятой строки
        QStringList list = str.split(",",QString::SkipEmptyParts);

        // Проверка размера списка данных, он должен быть равен settings_->numberOfPoints
        if ( list.size() != settings_->numberOfPoints ) {
            qDebug() << "ZVL13::getFreqArraySize(), list size (" << list.size()<<") != settings_->numberOfPoints (" << settings_->numberOfPoints << ")";
            return 0;
        }

        // Формирование массива уровней мощности на частотах freqArray_
        for (int fr=0; fr<freqArraySize_; fr++) {
            power[fr][angIndex] = (list[ freqIndex_[fr] ]).toDouble();
        }
        return 1;

    } catch (...) {
        qDebug() << "ZVL13::getFreqArraySize() catch exeption";
        return 0;
    }
}




void ZVL13::Settings::setParams()
{
    // Общие настройки
    sParam = "S21";
    centerFreq = 9345; // MHz
    spanFreq = 150.0; // MHz
    power = 0; // dBm
    numberOfPoints = 201; // things
    bandWidth = 10; // KHz
    avrgFactor = 1000; // things

    // Настройки временного фильтра
    xAxis = "DISTance";
    centerDist = 135; // m
    spanDist = 100; // m
    typeOfFilter = "BPass";

    // Настройки отображения оси уровней
    topScreenPowerLevel = -15; // dBm
    bottomScreenPowerLevel = -65; // dBm
}





