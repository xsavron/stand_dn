#include <algorithm> // std::max
#include <iterator> // std::distance
#include "include/task/taskFindZeros.h"

TaskFindZeros::TaskFindZeros(Driver *driver, Instrument *instrument) : Task(driver, instrument)
{
    qDebug() << "taskFindZeros()";

    kAvrgPower_ = 30;   // Количество устредняемых значений мощности в каждом положении антенны

    azimRawCenter_ = 0;
    tiltRawCenter_ = 0;
    azimNewRawCenter_ = 0;
    tiltNewRawCenter_ = 0;
    azimNewDegCenter_ = 0.0;
    tiltNewDegCenter_ = 0.0;
}

int TaskFindZeros::execute_()
{
    qDebug() << "\n\n" << "taskFindZeros->execute_() started" << "\n";

    int res = 1;

    emit setProgress(0);

    checkInstrumentConnection_(); // Однократная проверка: существует ли связь с измерительным прибором?
    checkDriverConnection_(); // Однократная проверка: существует ли связь с антенным блоком?

    if (!driverIsConnected_ || !instrumentIsConnected_) { // Если отсутствует связь с прибором или приводом , то ...
        qDebug() << "TaskCreateDn->execute_() fail";
        emit echo("Проверка завершена с ошибкой.", Qt::red);
        return 0; // ... выполнение run_() прекращается
    }

    // Подготовка
    instrument_->preSet();

    run_(); // ... выполняется целевая функция задачи

    // Завершение
    driver_->setPosition(0,0);
    instrument_->finalSet();
    qDebug() << "TaskFindZeros->execute_() finished";

    return res;
}

void TaskFindZeros::run_()
{
    double nc1, nc2, azimMinuteShift, tiltMinuteShift;
    int signAzim, signTilt;

    driver_->setPosition(0.0, 0.0);
    driver_->getUnitSigns( signAzim, signTilt);
    findFrequency( driver_->get_center_freq() );    if (isFinished_) {return;}

    // Прием "сырых" значений нулей
    driver_->getRawCenter(azimRawCenter_, tiltRawCenter_);
    emit echo("Исходые значения нулей:\t"
        "ant.azim.center "+QString::number(azimRawCenter_)+";\t"
        "ant.tilt.center "+QString::number(tiltRawCenter_)+".");

    // Предварительное запоминание новых значений нулей
    azimNewRawCenter_ = azimRawCenter_;
    tiltNewRawCenter_ = tiltRawCenter_;
    azimNewDegCenter_ = driver_->toDegree(azimNewRawCenter_ - azimRawCenter_);
    tiltNewDegCenter_ = driver_->toDegree(tiltNewRawCenter_ - tiltRawCenter_);

    double azimDiv, azimStep;
    double tiltDiv, tiltStep;

    qDebug() << "azimNewRawCenter_ = azimRawCenter_ =" << azimNewRawCenter_ << "tiltNewRawCenter_ = tiltRawCenter_ =" << tiltNewRawCenter_;

    repeatingNumber_ = 2;   // Количество повторов задачи
    for (int i = 0; i < repeatingNumber_; i++) {

        qDebug() << "i =" << i << "******************************************";

        if (i == 0) {
            azimDiv = 25.0;
            azimStep = 2.0;
            tiltDiv = 25.0;
            tiltStep = 2.0;
        }

        if (i == 1) {
            azimDiv = 7.0;
            azimStep = 1.0;
            tiltDiv = 7.0;
            tiltStep = 1.0;
        }

        // Проход по азимуту вправо
        emit setProgress( (25+100*i)/repeatingNumber_);
        createAzimArrays("toRight", azimDiv, azimStep); // Заполнение массива углов по азимуту вправо (от минуса к плюсу)
        scanAzim();     if (isFinished_) {return;} // Сканирование и считывание значений уровня принимаемой мощности
        nc1 = calcNewCenter(azimDegGet_, azimPower_, azimSize_); // Расчет направления электрической оси
        deleteAzimArrays();
        qDebug() << "azim to right nc1 = " << nc1;

        // Проход по азимуту влево
        emit setProgress( (50+100*i)/repeatingNumber_);
        createAzimArrays("toLeft", azimDiv, azimStep); // Заполнение массива углов по азимуту влево (от плюса к минусу)
        scanAzim();     if (isFinished_) {return;} // Сканирование и считывание значений уровня принимаемой мощности
        nc2 = calcNewCenter(azimDegGet_, azimPower_, azimSize_); // Расчет направления электрической оси
        deleteAzimArrays();
        qDebug() << "azim to left nc2 = " << nc2;

        // Расчёт смещения электрической оси
        azimNewDegCenter_ = (nc1 + nc2)/2; // Среднее по двум сканам направление электрической оси (вещественное число)
        azimNewRawCenter_ = azimRawCenter_ + signAzim * driver_->toRaw(azimNewDegCenter_) ;  // Направление электрической оси в отсчетах датчика (целое число)

        if (azimNewRawCenter_ > 4095) azimNewRawCenter_ -= 4095;
        if (azimNewRawCenter_ < 0) azimNewRawCenter_ += 4095;

         // Направление электрической оси в градусах
        azimMinuteShift = round( 60 * azimNewDegCenter_ ); // Смещение электрической оси в минутах

        qDebug() << "azimNewDegCenter_ = " << azimNewDegCenter_ << "; azimMinuteShift = " << azimMinuteShift << "\'";
        qDebug() << "azimNewRawCenter_ = " << azimNewRawCenter_;

        // Проход по наклону вверх
        emit setProgress( (75+100*i)/repeatingNumber_);
        createTiltArrays("toUp", tiltDiv, tiltStep); // Заполнение массива углов по наклону вверх (от минуса к плюсу)
        scanTilt();     if (isFinished_) {return;} // Сканирование и считывание значений уровня принимаемой мощности
        nc1 = calcNewCenter(tiltDegGet_, tiltPower_, tiltSize_); // Расчет направления электрической оси
        deleteTiltArrays();
        qDebug() << "tilt to up nc1 = " << nc1;

        // Проход по наклону вниз
        emit setProgress( (100+100*i)/repeatingNumber_);
        createTiltArrays("toDown", tiltDiv, tiltStep); // Заполнение массива углов по наклону вниз (от плюса к минусу)
        scanTilt();     if (isFinished_) {return;} // Сканирование и считывание значений уровня принимаемой мощности
        nc2 = calcNewCenter(tiltDegGet_, tiltPower_, tiltSize_); // Расчет направления электрической оси
        deleteTiltArrays();
        qDebug() << "tilt to down nc2 = " << nc2;

        // Расчёт среднего смещения по двум сканам
        tiltNewDegCenter_ = (nc1 + nc2)/2; // Среднее по двум сканам направление электрической оси (вещественное число)
        tiltNewRawCenter_ = tiltRawCenter_ + signTilt * driver_->toRaw(tiltNewDegCenter_) ;  // Направление электрической оси в отсчетах датчика (целое число)

        if (tiltNewRawCenter_ > 4095) tiltNewRawCenter_ -= 4095;
        if (tiltNewRawCenter_ < 0) tiltNewRawCenter_ += 4095;

         // Направление электрической оси в градусах
        tiltMinuteShift = round( 60 * tiltNewDegCenter_ ); // Смещение электрической оси в минутах

        qDebug() << "tiltNewDegCenter_ = " << tiltNewDegCenter_ << "; tiltMinuteShift = " << tiltMinuteShift << "\'";
        qDebug() << "tiltNewRawCenter_ = " << tiltNewRawCenter_;
    }

    // Завершение
    emit echo("Новые значения нулей:\t"
        "ant.azim.center "+QString::number(azimNewRawCenter_)+";\t"
        "ant.tilt.center "+QString::number(tiltNewRawCenter_)+".");
    emit echo("Отклонения оси: \t"
              "по азимуту: "+QString::number(azimMinuteShift)+"\';\t"
              "по наклону: "+QString::number(tiltMinuteShift)+"\'.");

    if (fabs(azimMinuteShift)<=20 && fabs(tiltMinuteShift)<=20) { // Если отклонения по обеим осям не превышают ±20 угловых минут
        emit echo("Настройки соответствуют ТУ. Cохранение новых значений не требуется.");
    }
    else {
        emit echo("Настройки НЕ СООТВЕТСТВУЮТ ТУ !!! Требуется сохранение новых значений.", Qt::red);
    }
    emit echo("Проверка завершена.", Qt::blue);
}

void TaskFindZeros::createAzimArrays(const QString &direction, const double &azimDegDiviation, const double &azimDegStep)
// Заполнение массива углов и мощностей для сканирования по азимуту
{
    int sign;
    if (direction == "toRight") {
        sign = 1;
    }
    if (direction == "toLeft") {
        sign = -1;
    }

    azimSize_ = 2 * floor(azimDegDiviation / azimDegStep) + 1;

    azimDegSet_ = new double[azimSize_];       // Инициализация массива заданных углов в градусах
    azimDegGet_ = new double[azimSize_];    // Инициализация массива углов в градусах  принятых от радара
    azimPower_ = new double[azimSize_];     // Инициализация массивова уровней мощности принятых от радара

    for (int i = 0; i < azimSize_; i++) { // Заполнение массива заданных углов

        azimDegSet_[i] = azimNewDegCenter_ - sign * ( floor(azimDegDiviation / azimDegStep) * azimDegStep ) + (sign * i * azimDegStep);
        //qDebug () << "azimDegSet_[" << i << "]" << azimDegSet_[i];
    }
}

void TaskFindZeros::createTiltArrays(const QString &direction, const double &tiltDegDiviation, const double &tiltDegStep)
// Заполнение массива углов и мощностей для сканирования по наклону
{
    int sign;
    if (direction == "toUp") {
        sign = 1;
    }
    if (direction == "toDown") {
        sign = -1;
    }

    tiltSize_ = 2 * floor(tiltDegDiviation / tiltDegStep) + 1;

    tiltDegSet_ = new double[tiltSize_];       // Инициализация массива заданных углов в градусах
    tiltDegGet_ = new double[tiltSize_];    // Инициализация массива углов в градусах  принятых от радара
    tiltPower_ = new double[tiltSize_];     // Инициализация массивова уровней мощности принятых от радара

    for (int i = 0; i < tiltSize_; i++) { // Заполнение массива заданных углов
        tiltDegSet_[i] = tiltNewDegCenter_ - sign * ( floor(tiltDegDiviation / tiltDegStep) * tiltDegStep ) + (sign * i * tiltDegStep);
        //qDebug () << "tiltDegSet_[" << i << "]" << tiltDegSet_[i];
    }
}

void TaskFindZeros::deleteAzimArrays()
{
    delete [] azimDegGet_;
    delete [] azimDegSet_;
    delete [] azimPower_;
}

void TaskFindZeros::deleteTiltArrays()
{
    delete [] tiltDegGet_;
    delete [] tiltDegSet_;
    delete [] tiltPower_;
}

TaskFindZeros::~TaskFindZeros()
{
    delete instrument_;
    delete driver_;
    qDebug() << "~TaskFindZeros()";
}

void TaskFindZeros::scanAzim()
{
    double tiltDegGet; // Заглушка

    qDebug() << "scanAzim: tiltNewDegCenter_ = " << tiltNewDegCenter_;

    for (int az=0; az < azimSize_; az++) { // Перебор по углам азимута
        driver_->setGetPosition(azimDegSet_[az], tiltNewDegCenter_, azimDegGet_[az], tiltDegGet);

        // Усреднение мощности kAvrgPower_ раз
        azimPower_[az] = 0;
        for (int k = 0; k < kAvrgPower_; k++) {
            azimPower_[az] += driver_->getPower();
        }
        azimPower_[az] /= kAvrgPower_;

        qDebug() << "avrg_azim_power = " << azimPower_[az];

        if (isFinished_) {return;}
    }
}

void TaskFindZeros::scanTilt()
{
    double azimDegGet; // Заглушка

    qDebug() << "scanTilt: azimNewDegCenter_ = " << azimNewDegCenter_;

    for (int tl=0; tl < tiltSize_; tl++) { // Перебор по углам наклона
        driver_->setGetPosition(azimNewDegCenter_, tiltDegSet_[tl], azimDegGet, tiltDegGet_[tl]);

        // Усреднение мощности kAvrgPower_ раз
        tiltPower_[tl] = 0;
        for (int k = 0; k < kAvrgPower_; k++) {
            tiltPower_[tl] += driver_->getPower();
        }
        tiltPower_[tl] /= kAvrgPower_;

        qDebug() << "avrg_tilt_power = " << tiltPower_[tl];

        if (isFinished_) {return;}
    }
}

double TaskFindZeros::calcNewCenter(double *angles, double *powerArray, const int size)
// Расчёт отклонения от нулевого направления, в отсчетах датчика
{
    // Максимальный уровень мощности и соответствующий индекс массива powerArray
    double *maxPower = std::max_element(powerArray,powerArray + size);
    int indexMaxPower = std::distance( powerArray, maxPower );
    //qDebug() << "indexMaxPower =" << indexMaxPower;

    double powerNorm[size]; // Нормировка на уровень +3 дб, т.е. max(power) = +3 дБ;
    double absPower[size]; // Модуль от power
    for (int i=0; i < size; i++) {
        powerNorm[i] = (powerArray[i] - *maxPower) + 3;
        absPower[i] = fabs(powerNorm[i]);

        //qDebug() << "powerArray[" << i <<"] =" << powerArray[i];
        //qDebug() << "powerNorm[" << i <<"] =" << powerNorm[i];

    }

    // Индекс левого минимума, относительно maxPower
    double *pl = std::min_element(absPower,absPower + indexMaxPower);
    int indexLeft = std::distance(absPower, pl);

    // Индекс правого минимума, относительно maxPower
    double *pr = std::min_element(absPower+indexMaxPower+1, absPower+size);
    int indexRight = std::distance(absPower, pr);

    // Уточнение индексов минимумов
    if (powerNorm[indexLeft]<0) {
        indexLeft = indexLeft + 1;
    }
    if (powerNorm[indexRight]<0) {
        indexRight = indexRight - 1;
    }

    /*// Поиск центра масс фигуры, ограниченной кривой powerArray
    // и снизу прямой на уровне минус 3 дБ от maxPower
    double iPower = 0.0;
    double sumPower = 0.0;
    int anglePrev = 0;
    for (int i=indexLeft; i <= indexRight; i++) {
        if (anglePrev == angles[i]) {
            powerArray[i] = 0;
        }
        else {
            anglePrev = angles[i];
        }
        iPower = iPower + angles[i] * powerArray[i];
        sumPower = sumPower + powerArray[i];
    }
    double newCenter = round(10000.0 * iPower/sumPower) / 10000.0;
    */


    int indexLeftPrev = indexLeft - 1;
    int indexRightNext = indexRight + 1;

    double angleLeft = interp(0.0, angles[indexLeftPrev], powerNorm[indexLeftPrev], angles[indexLeft], powerNorm[indexLeft]);
    double angleRight = interp(0.0, angles[indexRight], powerNorm[indexRight], angles[indexRightNext], powerNorm[indexRightNext]);

    double delta = ( angleRight - angleLeft ) / 2;
    double newCenter = angleLeft + delta;

    return newCenter;
}

double TaskFindZeros::interp(const double& y, const double& x0, const double& y0, const double& x1, const double& y1)
{
    return x0 + (x1 - x0) * (y - y0) / (y1 - y0);
}

void TaskFindZeros::findFrequency( const int &center_freq_mhz )
{
    emit echo("Поиск рабочей частоты.");
    int I2 = 150;
    int freqStep = 1;

    int freq = center_freq_mhz * 1e3 - I2 * freqStep;
    int freqTarget = freq;
    double powerCurr = -100;
    double powerMax = -100;
    for (int i = -I2; i < I2; i++) {
        freq += freqStep;
        instrument_->setRFKhz(freq);
        Sleep(100); // Маленькая пауза, для того, чтобы генератор и радар успели перестроиться
        powerCurr = driver_->getPower();
//        fprintf(stderr, "powerCurr=%f\n", powerCurr);
        if ( (powerMax < powerCurr) || ( i == -I2 ) ) {
            powerMax = powerCurr;
            freqTarget = freq;
        }
        emit setProgress( 100 * (i + I2) / (2*I2) );
        if (isFinished_) {return;}
        qDebug() << "freq=" << freq << "powerCurr=" << powerCurr << "powerMax=" << powerMax;
    }
    instrument_->setRFKhz(freqTarget);
    emit echo("Установлена рабочая частота: "+QString::number(freqTarget)+"000 Гц.");
}
