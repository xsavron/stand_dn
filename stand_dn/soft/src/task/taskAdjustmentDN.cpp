#include <math.h>       /* pow */
#include <QDir>
#include "include/task/taskAdjustmentDN.h"
#include "include/data/dataDnPlot.h"

TaskAdjustmentDN::TaskAdjustmentDN(Driver *driver, Instrument *instrument, WaveguideSwitch *waveguideSwitch, ReportDn *report, QString id)
    : Task(driver, instrument), waveguideSwitch_(waveguideSwitch), report_(report), id_(id)
{
    qDebug() << "taskAdjustmentDN()";

    // Выделение памяти и инициализация массива azimSetDeg_ и устанавка его размера azimSize_
    setAnglesArray_(45, 1, 15, 0.5, azimSetDeg_,azimSize_);
//    setAnglesArray_(16, 1, 15, 0.5, azimSetDeg_,azimSize_);
    // Выделение памяти под массив azimGetDeg_ принимаемых углов азимута, в градусах
    azimGetDeg_ = new double[azimSize_];

    // Выделяется память и заполняется массив tiltSetDeg_ и устанавливается его размер tiltSize_
    setAnglesArray_(30, 1, 15, 0.5, tiltSetDeg_,tiltSize_);
//    setAnglesArray_(16, 1, 15, 0.5, tiltSetDeg_,tiltSize_);
    // Выделение памяти под массив принимаемых углов наклона, в градусах
    tiltGetDeg_ = new double[tiltSize_];

    gainRupor_ = 84.528; //раз = 19.27 дБ
    // См. Протокол измерения коэффициента усиления рупорной антенны ТЮКН.464653.001

    setFreqAndPowlossArrays();

    powerRupor_ = new double * [freqSize_];
    for (int fr = 0; fr < freqSize_; fr++) {
        powerRupor_[fr] = new double [1]; // powerRupor_[fr][0]
    }

    // Выделение памяти под массивы уровней мощности
    powerAzim_ = new double * [freqSize_]; // powerAzim_[fr]
    powerTilt_ = new double * [freqSize_]; // powerTilt_[fr]
    for (int fr = 0; fr < freqSize_; fr++) {
        powerAzim_[fr] = new double [azimSize_]; // powerAzim_[fr][az]
        powerTilt_[fr] = new double [tiltSize_]; // powerTilt_[fr][tl]
    }

    // Выделение памяти под структуры данных
    dataReportAzim_ = new DataDnReport(freqSize_);
    dataReportTilt_ = new DataDnReport(freqSize_);
    // Выделение памяти под структуры указателей
    dataGraphAzim_ = new DataDnPlot();
    dataGraphTilt_ = new DataDnPlot();

    findLimits();
    f_correctBeamWidth_ = std::bind(&TaskAdjustmentDN::correctBeamWidth, this, _1);

    statusDriver = isOk;
    statusInstrument = isOk;
}

TaskAdjustmentDN::~TaskAdjustmentDN()
{
    delete dataReportAzim_; // Удаление структур
    delete dataReportTilt_;
    delete dataGraphAzim_;
    delete dataGraphTilt_;

    delete [] azimGetDeg_;
    delete [] tiltGetDeg_;
    delete [] azimSetDeg_;
    delete [] tiltSetDeg_;

    for (int fr = 0; fr < freqSize_; fr++) {
        delete [] powerRupor_[fr]; // Удаление массивов, определённых указателями powerRupor_[fr]
    }
    delete [] powerRupor_; // Удаление массива указателей powerRupor_

    for (int fr = 0; fr < freqSize_; fr++) {
        delete [] powerAzim_[fr]; // Удаление массивов, определённых указателями powerAzim_[fr]
    }
    delete [] powerAzim_; // Удаление массива указателей powerAzim_

    for (int fr = 0; fr < freqSize_; fr++) {
        delete [] powerTilt_[fr]; // Удаление массивов, определённых указателями powerTilt_[fr]
    }
    delete [] powerTilt_; // Удаление массива указателей powerTilt_

    delete [] powerLosses_;
    delete [] freq_;
    delete [] freqIndex_;

    delete report_;
    delete instrument_;
    delete driver_;
    delete waveguideSwitch_;

    qDebug() << "~TaskAdjustmentDN()";
}

void get_waveguide_adapter_losses(QSettings *settings, double *powerLosses)
{
    settings->beginGroup( "Waveguide_adapter" );
    powerLosses[0] = settings->value( "loss_f_9315", 0 ).toDouble(); qDebug() << "loss_f_9315 = " << powerLosses[0];
    powerLosses[1] = settings->value( "loss_f_9330", 0 ).toDouble(); qDebug() << "loss_f_9330 = " << powerLosses[1];
    powerLosses[2] = settings->value( "loss_f_9345", 0 ).toDouble(); qDebug() << "loss_f_9345 = " << powerLosses[2];
    powerLosses[3] = settings->value( "loss_f_9360", 0 ).toDouble(); qDebug() << "loss_f_9360 = " << powerLosses[3];
    powerLosses[4] = settings->value( "loss_f_9375", 0 ).toDouble(); qDebug() << "loss_f_9375 = " << powerLosses[4];
    settings->endGroup();
}

void get_coaxial_adapter_losses(QSettings *settings, double *powerLosses)
{
    settings->beginGroup( "Coaxial_adapter" );
    powerLosses[0] = settings->value( "loss_f_9330", 0 ).toDouble(); qDebug() << "loss_f_9330 = " << powerLosses[0];
    powerLosses[1] = settings->value( "loss_f_9345", 0 ).toDouble(); qDebug() << "loss_f_9345 = " << powerLosses[1];
    powerLosses[2] = settings->value( "loss_f_9360", 0 ).toDouble(); qDebug() << "loss_f_9360 = " << powerLosses[2];
    powerLosses[3] = settings->value( "loss_f_9375", 0 ).toDouble(); qDebug() << "loss_f_9375 = " << powerLosses[3];
    settings->endGroup();
}

void init_losses(QSettings *settings)
{
    settings->beginGroup( "Waveguide_adapter" );
    if (!settings->contains("loss_f_9315")){ settings->setValue( "loss_f_9315", 0.471 ); }
    if (!settings->contains("loss_f_9330")){ settings->setValue( "loss_f_9330", 1.171 ); }
    if (!settings->contains("loss_f_9345")){ settings->setValue( "loss_f_9345", 1.150 ); }
    if (!settings->contains("loss_f_9360")){ settings->setValue( "loss_f_9360", 0.867 ); }
    if (!settings->contains("loss_f_9375")){ settings->setValue( "loss_f_9375", 0.912 ); }
    settings->endGroup();

    settings->beginGroup( "Coaxial_adapter" );
    if (!settings->contains("loss_f_9330")){ settings->setValue( "loss_f_9330", 1.876 ); }
    if (!settings->contains("loss_f_9345")){ settings->setValue( "loss_f_9345", 1.540 ); }
    if (!settings->contains("loss_f_9360")){ settings->setValue( "loss_f_9360", 1.412 ); }
    if (!settings->contains("loss_f_9375")){ settings->setValue( "loss_f_9375", 1.654 ); }
    settings->endGroup();
}

void TaskAdjustmentDN::setFreqAndPowlossArrays()
{
    QSettings *loss_keys = new QSettings("ini/losses.ini", QSettings::IniFormat);
    init_losses(loss_keys);

    // Для изделий Контур-10Ц и {решетка 610; фланец - волновод; тех.привод 106}
    if ( id_.contains("А813-") || id_.contains("ВЩР ТЮКН.468341.040 (610") ) {
        freqSize_ = 5;
        freq_ = new double[freqSize_] {9315.0, 9328.5, 9345.0, 9360.0, 9375.0};
        powerLosses_ = new double[freqSize_];
        get_waveguide_adapter_losses(loss_keys, powerLosses_);
        freqIndex_ = new int [freqSize_] {0, 0, 0, 0, 0};
    }

    // Для {решетки 330-560; фланец - маленький волновод; тех.привод К10М}
    if ( id_.contains("ВЩР ТЮКН.468341.035 (300") ||
         id_.contains("ВЩР ТЮКН.468341.037 (380") ||
         id_.contains("ВЩР ТЮКН.468341.038 (440") ||
         id_.contains("ВЩР ТЮКН.468341.039 (560")    ) {
        freqSize_ = 4;
        freq_ = new double[freqSize_] {9328.5, 9345.0, 9360.0, 9375.0};
        double pl[5];
        get_waveguide_adapter_losses(loss_keys, pl);
        powerLosses_ = new double[freqSize_];
        powerLosses_[0] = pl[1]; powerLosses_[1] = pl[2];
        powerLosses_[2] = pl[3]; powerLosses_[3] = pl[4];

        freqIndex_ = new int [freqSize_] {0, 0, 0, 0};
    }

    // Для изделий Контур-10М (старая) и {решетки 760; фланец-sma; тех.привод К10М}
    if ( id_.contains(": А813М-") ||
         id_.contains("ВЩР ТЮКН.468341.025 (760") ||
         id_.contains("ВЩР ТЮКН.468341.042 (760") ) {
        freqSize_ = 4;
        freq_ = new double[freqSize_] {9328.5, 9345.0, 9360.0, 9375.0};
        powerLosses_ = new double[freqSize_];
        get_coaxial_adapter_losses(loss_keys, powerLosses_);
        freqIndex_ = new int [freqSize_] {0, 0, 0, 0};
    }

    // Для изделий Контур-10СВ (старая)
    if ( id_.contains("А813СВ") ) {
        freqSize_ = 4;
        freq_ = new double[freqSize_] {9328.5, 9345.0, 9360.0, 9375.0};
        powerLosses_ = new double[freqSize_];
        get_coaxial_adapter_losses(loss_keys, powerLosses_);
        freqIndex_ = new int [freqSize_] {0, 0, 0, 0};
    }

    instrument_->setFreqArray(freq_, freqIndex_, freqSize_); // Передача заданных частот в instrument_
}

void TaskAdjustmentDN::findLimits()
// Установка ограничений параметров ВЩАР, в соответствии с требованиями ТУ
{
    // Контур-10Ц, Серия 106
    if ( id_.contains("А813-0106.1") ) {    qDebug() << "440x440" << "A813-0106.1";
        setLimits(1150.0 /*30.6 дБ*/, 1.0/3 /* 20 угл. минут */, 5.5, -20.0, 1.0/3 /* 20 угл. минут */, 5.5, -20.0); return;
    }
    if ( id_.contains("А813-0106 ") ) {     qDebug() << "240x380" << "A813-0106";
        setLimits(500.0 /*27.0 дБ*/, 1.0/3 /* 20 угл. минут */, 6.5, -20.0, 1.0/3 /* 20 угл. минут */, 10.0, -13.0); return;
    }

    // Контур-10Ц, Серия 109
    if ( id_.contains("А813-0109.1") ) {    qDebug() << "240x380" << "A813-0109.1";
        setLimits(500.0 /*27.0 дБ*/, 1.0/3 /* 20 угл. минут */, 6.5, -20.0, 1.0/3 /* 20 угл. минут */, 10.0, -20.0); return;
    }
    if ( id_.contains("А813-0109.2") ) {    qDebug() << "440x440" << "A813-0109.2";
        setLimits(1150.0 /*30.6 дБ*/, 1.0/3 /* 20 угл. минут */, 5.5, -20.0, 1.0/3 /* 20 угл. минут */, 5.5, -20.0); return;
    }
    if ( id_.contains("А813-0109.3") ) {    qDebug() << "560x560" << "A813-0109.3";
        setLimits(1860.0 /*32.7 дБ*/, 1.0/3 /* 20 угл. минут */, 4.25, -23.0, 1.0/3 /* 20 угл. минут */, 4.25, -23.0); return;
    }
    if ( id_.contains("А813-0109.4") ) {    qDebug() << "380x380" << "A813-0109.4";
        setLimits(750.0 /*28.8 дБ*/, 1.0/3 /* 20 угл. минут */, 6.5, -20.0, 1.0/3 /* 20 угл. минут */, 6.5, -20.0); return;
    }
    if ( id_.contains("А813-0109") ) {      qDebug() << "300x300" << "A813-0109";
        setLimits(500.0 /*27.0 дБ*/, 1.0/3 /* 20 угл. минут */, 8.5, -20.0, 1.0/3 /* 20 угл. минут */, 8.5, -20.0); return;
    }

    // Решетки для 1А813М-ХХХ
    if ( id_.contains("ТЮКН.468341.035") ) {      qDebug() << "300x300";
        setLimits(400.0 /*26.0 дБ*/, 1.0/3 /* 20 угл. минут */, 8.5, -20.0, 1.0/3 /* 20 угл. минут */, 8.5, -20.0); return;
    }
    if ( id_.contains("ТЮКН.468341.037") ) {      qDebug() << "380x380";
        setLimits(850.0 /*29.3 дБ*/, 1.0/3 /* 20 угл. минут */, 6.5, -20.0, 1.0/3 /* 20 угл. минут */, 6.5, -20.0); return;
    }
    if ( id_.contains("ТЮКН.468341.038") ) {      qDebug() << "440x440";
        setLimits(1150.0 /*30.6 дБ*/, 1.0/3 /* 20 угл. минут */, 5.5, -20.0, 1.0/3 /* 20 угл. минут */, 5.5, -20.0); return;
    }
    if ( id_.contains("ТЮКН.468341.039") ) {      qDebug() << "560x560";
        setLimits(1500.0 /*31.8 дБ*/, 1.0/3 /* 20 угл. минут */, 4.25, -23.0, 1.0/3 /* 20 угл. минут */, 4.25, -23.0); return;
    }

    // Решетки для А813М-ХХХ-XX
    if ( id_.contains("А813М-300") ) {      qDebug() << "300x300";
        setLimits(400.0 /*26.0 дБ*/, 1.0/3 /* 20 угл. минут */, 8.5, -20.0, 1.0/3 /* 20 угл. минут */, 8.5, -20.0); return;
    }
    if ( id_.contains("А813М-380") ) {      qDebug() << "380x380";
        setLimits(850.0 /*29.3 дБ*/, 1.0/3 /* 20 угл. минут */, 6.5, -20.0, 1.0/3 /* 20 угл. минут */, 6.5, -20.0); return;
    }
    if ( id_.contains("А813М-440") ) {      qDebug() << "440x440";
        setLimits(1150.0 /*30.6 дБ*/, 1.0/3 /* 20 угл. минут */, 5.5, -20.0, 1.0/3 /* 20 угл. минут */, 5.5, -20.0); return;
    }
    if ( id_.contains("А813М-560") ) {      qDebug() << "560x560";
        setLimits(1500.0 /*31.8 дБ*/, 1.0/3 /* 20 угл. минут */, 4.25, -23.0, 1.0/3 /* 20 угл. минут */, 4.25, -23.0); return;
    }

    // А813СВ (изделие ТЮКН.461331.016) и решетки для Монокля
    if ( id_.contains(": А813СВ") ) {      qDebug() << "СВ 760x760";
        setLimits(2500.0 /*34.0 дБ*/, 1.0/3 /* 20 угл. минут */, 3.25, -25.0, 1.0/3 /* 20 угл. минут */, 3.25, -25.0); return;
    }
    if ( id_.contains("ТЮКН.468341.025") ) {      qDebug() << "Монокль военный 760x760";
        setLimits(2500.0 /*34.0 дБ*/, 1.0/3 /* 20 угл. минут */, 3.25, -25.0, 1.0/3 /* 20 угл. минут */, 3.25, -25.0); return;
    }
    if ( id_.contains("ТЮКН.468341.042") ) {      qDebug() << "Монокль гражданский 760x760";
        setLimits(2500.0 /*34.0 дБ*/, 1.0/3 /* 20 угл. минут */, 3.25, -25.0, 1.0/3 /* 20 угл. минут */, 3.25, -25.0); return;
    }

    // 1А813СВ (изделие ТЮКН.461331.016-01) 1А813СВ.1 (изделие ТЮКН.461331.016-02) и решетка для них
    if ( id_.contains("ТЮКН.468341.040") ) {      qDebug() << "610х610";
        setLimits(2000.0 /*33.0 дБ*/, 1.0/3 /* 20 угл. минут */, 4.00, -25.0, 1.0/3 /* 20 угл. минут */, 4.00, -25.0); return;
    }
    if ( id_.contains(": 1А813СВ ") ) {      qDebug() << "Сдвоенный блок 1А813СВ 610x610";
        setLimits(2000.0 /*33.0 дБ*/, 1.0/3 /* 20 угл. минут */, 4.00, -25.0, 1.0/3 /* 20 угл. минут */, 4.00, -25.0); return;
    }
    if ( id_.contains(": 1А813СВ.1") ) {      qDebug() << "Одинарный блок 1А813СВ.1 610x610";
        setLimits(2000.0 /*33.0 дБ*/, 1.0/3 /* 20 угл. минут */, 4.00, -25.0, 1.0/3 /* 20 угл. минут */, 4.00, -25.0); return;
    }
}

void TaskAdjustmentDN::write_dn_data_file(const scan_plane_t &scan_plane, double *angles, double **power, const int &powerSize, DataDnReport *data)
{
    QDir dir("dn_data");
    if ( !dir.exists() ){ dir.mkpath("."); }

    QString file_name;

    switch ( scan_plane )
    {
        case azim:
            file_name = "_dn_azim.txt";
            break;
        case tilt:
            file_name = "_dn_tilt.txt";
            break;
    }
    file_name = QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm") + file_name;
    QFile file( dir.filePath( file_name ) );

    if(file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream stream(&file);
        stream.setFieldWidth(10);
        stream.setFieldAlignment(QTextStream::AlignRight);

        for (int fr = 0; fr < data->freqSize; fr++) {
            stream << "frequency = " << data->freq[fr];
            stream << "size = " << powerSize;
            for (int i=0; i < powerSize; i++) {
                stream << "ang = " << angles[i] << ";  power = " << power[fr][i];
            }
        }
        file.close();
    }
}

int TaskAdjustmentDN::execute_()
{
    qDebug() << "\n\n" << "taskAdjustmentDN->execute_() started" << "\n";

    int res = 1;

    emit setProgress(0);

    checkInstrumentConnection_(); // Однократная проверка: существует ли связь с измерительным прибором?
    checkDriverConnection_(); // Однократная проверка: существует ли связь с антенным блоком?

    if (!driverIsConnected_ || !instrumentIsConnected_) { // Если отсутствует связь с прибором или приводом , то ...
        qDebug() << "TaskAdjustmentDN->execute_() fail";
        emit echo("Проверка завершена с ошибкой.", Qt::red);
        return 0; // ... выполнение execute_() прекращается
    }

    // Калибровка по коэффициенту усиления
    emit echo("Калибровка трактов по рупорной антенне.");

    driver_->setPosition(azimSetDeg_[0], -27.0); // Отведение зеркала антенны влево-вниз
    if ( !gainCalibration() ) { // Калибровка по коэффициенту усиления
        if ( !isFinished_ ) {
            emit echo("Задача остановлена. Приняты некорректные данные от измерительного прибора", Qt::red);
        }
        goto done;
    }

    // Сканирование в азимутальной плоскости и предварительная обработка данных
    setProgress( 0 );
    emit echo("Оценка диаграммы направленности в азимутальной плоскости.");
    driver_->setPosition(azimSetDeg_[0], 0.0);
    if ( !scanAzim() ) { // Сканирование и считывание уровней мощности
        res = 0;
        if ( !isFinished_ ) {
            emit echo("Задача остановлена. Приняты некорректные данные от измерительного прибора", Qt::red);
        }
        goto done;
    }
    driver_->setPosition(0.0, 0.0);
    processing(azimGetDeg_, powerAzim_, azimSize_, dataReportAzim_); // Обработка полученных данных
    normalizationPower(powerAzim_, freqSize_, azimSize_); // Нормировка уровней мощности
    write_dn_data_file(azim, azimGetDeg_, powerAzim_, azimSize_, dataReportAzim_); // Запись данных мощности в файл

    // Сканирование в плоскости наклона и предварительная обработка данных
    setProgress( 50 );
    emit echo("Оценка диаграммы направленности в плоскости наклона.");
    driver_->setPosition(0.0, tiltSetDeg_[0]);
    if ( !scanTilt() ) { // Сканирование и считывание уровней мощности
        res = 0;
        if ( !isFinished_ ) {
            emit echo("Задача остановлена. Приняты некорректные данные от измерительного прибора", Qt::red);
        }
        goto done;
    }
    driver_->setPosition(0.0, 0.0);
    processing(tiltGetDeg_, powerTilt_, tiltSize_, dataReportTilt_); // Обработка полученных данных
    normalizationPower(powerTilt_, freqSize_, tiltSize_); // Нормировка уровней мощности
    write_dn_data_file(tilt, tiltGetDeg_, powerTilt_, tiltSize_, dataReportTilt_); // Запись данных мощности в файл

    emit echo("Формируется протокол.");
    // Заполнение массивов структур для отрисовки графиков
    dataGraphAzim_->setArrays(freq_, azimGetDeg_, powerAzim_, freqSize_, azimSize_);
    dataGraphTilt_->setArrays(freq_, tiltGetDeg_, powerTilt_, freqSize_, tiltSize_);

    // Создание протокола
    report_->Create(dataGraphAzim_, dataGraphTilt_, dataReportAzim_, dataReportTilt_);
    emit echo("Протокол сформирован. Проверка успешно завершена.", Qt::blue);
    qDebug() << "TaskAdjustmentDN->execute_() successfully done";

    // Завершение
    done:
    driver_->setPosition(0.0, 0.0);
    setProgress( 0 );

    if ( statusInstrument == isOk ) {
        instrument_->finalSet(); // Возврат настроек измерительного инструмента
    }

    return res;
    qDebug() << "TaskAdjustmentDN->execute_() finished";
}

int TaskAdjustmentDN::gainCalibration()
// Калибровка по коэффициенту усиления
{
    waveguideSwitch_->attachTo("rupor"); // Установка волноводного переключателя в положение приёма через рупор
    if ( !getPowerRupor() ) {
        return 0;
    }
    waveguideSwitch_->attachTo("antenna"); // Установка волноводного переключателя в положение приёма через антенную решётку
    return 1;
}


int TaskAdjustmentDN::getPowerRupor()
// Приём мощности через канал рупора
{
    setProgress( 30 );

    if ( !instrument_->preSet() ) { // Установка предварительных настроек измерительного инструмента
        return statusInstrument = isFailed;
    }

    for (int i = 30; i<=50; i+=1) {
        wait(2); if (isFinished_) return 0;
        setProgress( i );
    }

    if ( !instrument_->turnAverage(Instrument::on) ) { // Включение режима усреднения
        return statusInstrument = isFailed;
    }

    for (int i = 50; i<=100; i+=1) {
        wait(4); if (isFinished_) return 0;
        setProgress( i );
    }

    if ( !instrument_->getPower(powerRupor_, 0) ) { // Приём значений мощности по каналу рупора
        qDebug() << "TaskAdjustmentDN::getPowerRupor(), instrument_->getPower = false";
        return statusInstrument = isFailed;
    }

    if ( !instrument_->setDataMem() )  {
        return statusInstrument = isFailed;
    }

    if ( !instrument_->turnAverage(Instrument::off) ) { // Отключение режима усреднения
        return statusInstrument = isFailed;
    }
    return 1;
}

void TaskAdjustmentDN::setAnglesArray_(const double &halfSpanFull, const double &stepRough,
                                   const double &halfSpanFine, const double &stepFine, double *&angles, int &angleSize)
// Создание массива заданных углов поворота привода.
// Заполняется массив azimSetDeg_ или tiltSetDeg_
// и устанавливается размер массива azimSize_ или tiltSize_ соответственно
{
    // halfSpanFull - Полудиапазон всех углов
    // halfSpanFine - Полудиапазон точных углов
    // stepRough - Грубый шаг по углу
    // stepFine - Точный шаг по углу

    // Половина количества точных отсчетов
    int ticksFine = floor(halfSpanFine / stepFine);
    // Половина количества грубых отсчетов
    int ticksRough = floor((halfSpanFull - ticksFine * stepFine) / stepRough);
    // Половина всех отсчетов
    int ticksBoth = ticksFine + ticksRough;

    if (halfSpanFull >= halfSpanFine) { // Если full span >= fine span, то ...
        angleSize = 2 * ticksBoth + 1; // Грубые и точные отсчеты
    }
    else {
        angleSize = 2 * ticksFine + 1; // Только точные отсчеты
    }

    angles = new double[angleSize];

    // Магия
    for (int i = -ticksFine; i <= ticksFine; i++) {
        angles[ticksBoth+i] = i * stepFine;
    }
    for (int i = 1; i <= ticksRough; i++) {
        angles[ticksBoth+ticksFine+i] =   i*stepRough + ticksFine*stepFine;
        angles[ticksBoth-ticksFine-i] = -(i*stepRough + ticksFine*stepFine);
    }
}

int TaskAdjustmentDN::scanAzim()
{
    double tiltDeg;
    for (int az=0; az < azimSize_; az++) {

        if (isFinished_) {
            qDebug() << "TaskAdjustmentDN::scanAzim, isFinished_ = true ";
            return 0;
        }

        emit setProgress( 100.0*az / (azimSize_-1) );
//        azimGetDeg_[az] = 0;

        driver_->setGetPosition(azimSetDeg_[az], 0.0, azimGetDeg_[az], tiltDeg);
        wait(25);
        qDebug() << "-----     azimDeg = " << azimGetDeg_[az] << "tiltDeg = " << tiltDeg;
        instrument_->turnAverage(Instrument::on); // Включение режима усреднения
        wait(150);
        if ( ! instrument_->getPower(powerAzim_, az) ) { // Приём значений мощности
            if ( isFinished_ ) {
                qDebug() << "TaskAdjustmentDN::scanAzim(), isFinished_ = true";
            }
            else {
                qDebug() << "TaskAdjustmentDN::scanAzim(), instrument_->getPower = false";
            }
            return 0;
        }
        instrument_->turnAverage(Instrument::off); // Отключение режима усреднения
    }
    return 1;
}

int TaskAdjustmentDN::scanTilt()
{
    double azimDeg;
    for (int tl=0; tl < tiltSize_; tl++) {

        if (isFinished_) {
            qDebug() << "TaskAdjustmentDN::scanTilt, isFinished_ = true ";
            return 0;
        }

        emit setProgress( 100.0*tl / (tiltSize_-1) );
//        tiltGetDeg_[tl] = 0;

        driver_->setGetPosition(0.0, tiltSetDeg_[tl], azimDeg, tiltGetDeg_[tl]);
        wait(25);
        qDebug() << "-----     azimDeg = " << azimDeg << "tiltDeg = " << tiltGetDeg_[tl] ;
        instrument_->turnAverage(Instrument::on); // Включение режима усреднения
        wait(150);

        if ( ! instrument_->getPower(powerTilt_, tl) ) { // Приём значений мощности
            if ( isFinished_ ) {
                qDebug() << "TaskAdjustmentDN::scanTilt(), isFinished_ = true";
            }
            else {
                qDebug() << "TaskAdjustmentDN::scanTilt(), instrument_->getPower = false";
            }
            return 0;
        }
        instrument_->turnAverage(Instrument::off); // Отключение режима усреднения
    }
    return 1;
}

void TaskAdjustmentDN::normalizationPower(double **powerArray, const int& FreqSize, const int& AngSize)
{
    double powerMaxMax = -INFINITY;
    double max;

    qDebug().nospace() << "\nCalibration factors:";

    // Поиск максимальной мощности во всем массиве powerArray
    for (int f_index = 0; f_index < FreqSize; f_index++) {
         max = *std::max_element(powerArray[f_index],powerArray[f_index] + AngSize);

         qDebug().nospace() << "Power difference[" << f_index << "] = " << max
                            << ", Сompensation factor : powerLosses_[" << f_index << "] = " << powerLosses_[f_index]
                            << ", New powerLosses_[" << f_index << "] = " << powerLosses_[f_index]-max;

         if (max > powerMaxMax) {
             powerMaxMax = max;
         }
    }
    // Нормировка значений в массиве powerArray на уровень powerMaxMax
    for (int f_index = 0; f_index < FreqSize; f_index++) {
        for (int ang_index=0; ang_index < AngSize; ang_index++) {
            powerArray[f_index][ang_index] -= powerMaxMax;
        }
    }
}

void TaskAdjustmentDN::processing(double *angles, double **power, const int &powerSize, DataDnReport *data)
{
    // Обработка данных
    // Вычисление
    for (int fr = 0; fr < freqSize_; fr++) {

        data->freq[fr] = freq_[fr];

        qDebug() << "\nfr =" << fr << "freq_[fr] = " << freq_[fr];

        compensationOfLosses(powerLosses_[fr], power[fr], powerRupor_[fr][0], powerSize);
        findGain(gainRupor_, power[fr], powerSize, data->gain[fr]);

        //findCenterDeviation(angles, power[fr], powerSize, data->deviation[fr]);
        //findBeamWidth(angles, power[fr], powerSize, data->beamWidth[fr]);

        findCenterDeviationAndBeamWidth(angles, power[fr], powerSize, data->deviation[fr], data->beamWidth[fr]);
        findSidelobeLevel_(angles, power[fr], powerSize, data->sidelobeLevel[fr]);
    }

    // Поиск экстремумов по частотам
    data->gainMin = std::min_element(data->gain,data->gain + freqSize_);
    data->deviationMax = std::max_element(data->deviation,data->deviation + freqSize_,[](double a, double b) { return fabs(a) < fabs(b); });
    data->beamWidthMax = std::max_element(data->beamWidth,data->beamWidth + freqSize_);
    data->sidelobeLevelMax = std::max_element(data->sidelobeLevel,data->sidelobeLevel + freqSize_);

    f_correctBeamWidth_(data);

    // Сравнение экстремумов с порогами и оценка результатов
    data->estimations->gain = *data->gainMin > data->limits->gain;
    data->estimations->deviation = fabs( *data->deviationMax ) < data->limits->deviation;
    data->estimations->beamWidth = *data->beamWidthMax < data->limits->beamWidth;
    data->estimations->sidelobeLevel = *data->sidelobeLevelMax < data->limits->sidelobeLevel;
}

void TaskAdjustmentDN::correctBeamWidth(DataDnReport *data)
{
    qDebug() << "ok";
    Q_UNUSED( data );
}

void TaskAdjustmentDN::setLimits(const double gain, const double deviationAzim, const double beamWidthAzim, const double sidelobeLevelAzim,
                             const double deviationTilt, const double beamWidthTilt, const double sidelobeLevelTilt)
{
    dataReportAzim_->limits->gain = gain;
    dataReportAzim_->limits->deviation = deviationAzim;
    dataReportAzim_->limits->beamWidth = beamWidthAzim;
    dataReportAzim_->limits->sidelobeLevel = sidelobeLevelAzim;

    dataReportTilt_->limits->gain = gain;
    dataReportTilt_->limits->deviation = deviationTilt;
    dataReportTilt_->limits->beamWidth = beamWidthTilt;
    dataReportTilt_->limits->sidelobeLevel = sidelobeLevelTilt;
}

void TaskAdjustmentDN::compensationOfLosses(const double &powerLosses, double *powerArray, const double &powerRupor, const int &size)
{
    for (int an=0; an < size; an++) {
        powerArray[an] = powerArray[an] + powerLosses  - powerRupor;
    }
}

void TaskAdjustmentDN::findGain(const double &gainRupor,
                              double *powerArray, const int &size, double &gain)
{
    // Максимальный уровень мощности массива powerArray
    double maxPower = *std::max_element(powerArray,powerArray + size);
    gain = gainRupor * pow( 10.0, 0.1*(maxPower) );
}

void TaskAdjustmentDN::findCenterDeviationAndBeamWidth(const double *angles, double *powerArray, const int &size,
                                     double &deviation, double &beamWidth)
{
    // Максимальный уровень мощности и соответствующий индекс массива powerArray
    double *maxPower = std::max_element(powerArray, powerArray + size);
    int indexMaxPower = std::distance( powerArray, maxPower );

    double powerNorm[size]; // powerArray, нормированный на уровень +3 дб, т.е. max(powerArray) = +3дБ
    double powerAbs[size]; // Модуль от powerNorm
    for (int i=0; i < size; i++) {
        powerNorm[i] = (powerArray[i] - *maxPower) + 3.0;
        powerAbs[i] = fabs( powerNorm[i] );
    }

    // Индекс левого минимума, относительно maxPower
    double *pl = std::min_element(powerAbs,powerAbs + indexMaxPower);
    int indexLeft = std::distance(powerAbs, pl);


    // Индекс правого минимума, относительно maxPower
    double *pr = std::min_element(powerAbs+indexMaxPower+1, powerAbs+size);
    int indexRight = std::distance(powerAbs, pr);

    // Уточнение индексов минимумов
    if ( powerNorm[indexLeft] < 0 ) {
        indexLeft = indexLeft + 1;
    }
    if ( powerNorm[indexRight] < 0 ) {
        indexRight = indexRight - 1;
    }

    // Поиск центра масс фигуры, ограниченной кривой powerArray
    // и снизу прямой на уровне минус 3 дБ от maxPower
    double iP = 0.0;
    double sumPower = 0.0;
    double anglePrev = NAN;
    for (int i=indexLeft; i <= indexRight; i++) {
        if (anglePrev == angles[i]) {
            powerNorm[i] = 0;
        }
        else {
            anglePrev = angles[i];
        }
        iP = iP + angles[i] * powerNorm[i];
        sumPower = sumPower + powerNorm[i];
    }
    deviation = iP/sumPower;
    //qDebug() << "deviation =" << deviation;

    int indexLeftPrev = indexLeft - 1;
    int indexRightNext = indexRight + 1;

    double angleLeft = interp(0.0, angles[indexLeftPrev], powerNorm[indexLeftPrev], angles[indexLeft], powerNorm[indexLeft]);
    double angleRight = interp(0.0, angles[indexRight], powerNorm[indexRight], angles[indexRightNext], powerNorm[indexRightNext]);
    beamWidth = angleRight - angleLeft;
    //qDebug() << "beamWidth =" << beamWidth;

}

void TaskAdjustmentDN::findCenterDeviation(double *angles, double *powerArray, const int &size, double &deviation)
// Расчёт отклонения от нулевого направления, в долях отсчетов датчика
{
    // Максимальный уровень мощности и соответствующий индекс массива powerArray
    double *maxPower = std::max_element(powerArray, powerArray + size);
    int indexMaxPower = std::distance( powerArray, maxPower );

    double powerNorm[size]; // powerArray, нормированный на уровень +3 дб, т.е. max(powerArray) = +3дБ
    double powerAbs[size]; // Модуль от powerNorm
    for (int i=0; i < size; i++) {
        powerNorm[i] = (powerArray[i] - *maxPower) + 3.0;
        powerAbs[i] = fabs( powerNorm[i] );
    }

    // Индекс левого минимума, относительно maxPower
    double *pl = std::min_element(powerAbs,powerAbs + indexMaxPower);
    int indexLeft = std::distance(powerAbs, pl);


    // Индекс правого минимума, относительно maxPower
    double *pr = std::min_element(powerAbs+indexMaxPower+1, powerAbs+size);
    int indexRight = std::distance(powerAbs, pr);

    // Уточнение индексов минимумов
    if ( powerNorm[indexLeft] < 0 ) {
        indexLeft = indexLeft + 1;
    }
    if ( powerNorm[indexRight] < 0 ) {
        indexRight = indexRight - 1;
    }

    // Поиск центра масс фигуры, ограниченной кривой powerArray
    // и снизу прямой на уровне минус 3 дБ от maxPower
    double iP = 0.0;
    double sumPower = 0.0;
    double anglePrev = NAN;
    for (int i=indexLeft; i <= indexRight; i++) {
        if (anglePrev == angles[i]) {
            powerNorm[i] = 0;
        }
        else {
            anglePrev = angles[i];
        }
        iP = iP + angles[i] * powerNorm[i];
        sumPower = sumPower + powerNorm[i];
    }
    deviation = iP/sumPower;
}

double TaskAdjustmentDN::interp(const double& y, const double& x0, const double& y0, const double& x1, const double& y1)
{
    return x0 + (x1 - x0) * (y - y0) / (y1 - y0);
}

void TaskAdjustmentDN::findBeamWidth(double *angles, double *powerArray, const int &size, double &beamWidth)
// Расчёт ширины главного лепестка диаграммы направленности, в градусах
{
    // Максимальный уровень мощности и соответствующий индекс массива powerArray
    double *maxPower = std::max_element(powerArray,powerArray + size);
    int indexMaxPower = std::distance( powerArray, maxPower );

    double powerNorm[size]; // powerArray, нормированный на уровень +3 дб, т.е. max(powerArray) = +3дБ
    double powerAbs[size]; // Модуль от powerNorm
    for (int i=0; i < size; i++) {
        powerNorm[i] = (powerArray[i] - *maxPower) + 3.0;
        powerAbs[i] = fabs( powerNorm[i] );

        //qDebug() << "i =" << i << "powerNorm[i] =" << powerNorm[i];
    }

    // Индекс левого минимума, относительно maxPower
    double *pl = std::min_element(powerAbs,powerAbs + indexMaxPower);
    int indexLeft = std::distance(powerAbs, pl);

    //qDebug() << "indexLeft =" << indexLeft;

    // Индекс правого минимума, относительно maxPower
    double *pr = std::min_element(powerAbs+indexMaxPower+1, powerAbs+size);
    int indexRight = std::distance(powerAbs, pr);

    //qDebug() << "indexRight =" << indexRight;

    // Уточнение индексов минимумов
    if ( powerNorm[indexLeft] < 0 ) {
        indexLeft = indexLeft + 1;
    }
    if ( powerNorm[indexRight] < 0 ) {
        indexRight = indexRight - 1;
    }

    // Поиск центра масс фигуры, ограниченной кривой powerArray
    // и снизу прямой на уровне минус 3 дБ от maxPower
    beamWidth = fabs( angles[indexLeft] - angles[indexRight] );

    //qDebug() << "angles[indexLeft] = " << angles[indexLeft] << "angles[indexRight] = " << angles[indexRight];
    qDebug() << "beamWidth = " << beamWidth;
}

void TaskAdjustmentDN::findSidelobeLevel_(double *angles, double *powerArray, const int &size, double &sidelobeLevel)
{
    // powerArray - строка отсчетов мощности, соответствующих одному скану на одной частоте

    // Указатель на самый максимальный элемент массива powerArray
    double *maxMax = std::max_element(powerArray,powerArray + size);
    // Индекс элемента maxMax
    int iMaxMax = std::distance( powerArray, maxMax );

    double *maxRight; // Указатель на правый максимум
    int iMaxRight; // Индекс элемента maxRight
    double *maxLeft; // Указатель на левый максимум
    int iMaxLeft; // Индекс элемента maxLeft
    double *curr; // Указатель на текущую границу области анализа массива powerArray
    int iCurr; // Индекс указателя currBegin
    // Минимально допустимая разница между углами,
    // связанными с элементами maxRight и curr и элементами maxLeft и curr
    const double deltaAngleMin = 0.7;

    // Анализ справа от maxMax (от элемента правее maxMax до последнего элемента)
    for (int i = iMaxMax; i < size; i++) {
        // Расчет границы (начала) области анализа
        curr = powerArray+i;
        // Поиск максимума в уменьшающейся области анализа
        maxRight = std::max_element( curr, powerArray+size );

        if (maxRight != curr ) { // Если найден максиму не в начале области анализа
            // Расчет индексов iMaxRight и iCurr
            iMaxRight = std::distance( powerArray, maxRight );
            iCurr = std::distance( powerArray, curr );

            // Проверка на сколько далеко друг от друга элементы maxRight и curr по оси углов
            // Если модуль разности углов более минимально допустимого, то ...
            if ( fabs(angles[iMaxRight] - angles[iCurr]) > deltaAngleMin ) {
                break; // Поиск правого максимума прекращается
            }
        }
    }
    // Правым максимумом считается элемент maxRight

    // Анализ слева от maxMax (от первого элемента до элемента левее maxMax)
    for (int i = iMaxMax; i >= 0; i--) {
        // Расчет границы (конца) области анализа
        curr = powerArray+i;
        // Поиск максимума в уменьшающейся области анализа
        maxLeft = std::max_element( powerArray, curr+1 );

        if (maxLeft != curr ) { // Если найден максиму не в конце области анализа
            // Расчет индексов iMaxLeft и iCurr
            iMaxLeft = std::distance( powerArray, maxLeft );
            iCurr = std::distance( powerArray, curr );

            // Проверка на сколько далеко друг от друга элементы maxLeft и curr по оси углов
            // Если модуль разности углов более минимально допустимого, то ...
            if ( fabs(angles[iMaxLeft] - angles[iCurr]) > deltaAngleMin ) {
                break; // Поиск левого максимума прекращается
            }
        }
    }
    // Левым максимумом считается элемент maxLeft

    // Уровень боковых лепестков относительно максимума определяется
    // как модуль разности между maxMax и наибольшим из maxLeft и maxRight
    sidelobeLevel = ( (*maxLeft >= *maxRight) ? *maxLeft : *maxRight ) - *maxMax;
}
