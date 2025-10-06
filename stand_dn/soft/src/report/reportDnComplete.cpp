#include "include/report/reportDnComplete.h"

ReportDnComplete::ReportDnComplete(const QString &description, const QString &driverSerialNumber, const QString &remark):
    ReportDn(description, driverSerialNumber, remark)
{
    qDebug() << "ReportDnComplete()";
}

ReportDnComplete::~ReportDnComplete()
{
    qDebug() << "~ReportDnComplete()";
}

void ReportDnComplete::setTable_(const DataDnReport *dataTable)
{
    table_ = doc_->querySubObject("Tables()")->
        querySubObject("Add(const QVariant&, const QVariant&, const QVariant&, const QVariant& DefaultTableBehavior, const QVariant& AutoFitBehavior)",
        para_->querySubObject("Range()")->asVariant(), (1+dataTable->freqSize+3), 5, 1, 1);

    // Заполнение ячеек в таблице построчное
    setCell_(1,1,"Частота, [МГц]","Таблица (заголовки граф)");
    setCell_(1,2,"Коэффициент усиления, [ед.]","Таблица (заголовки граф)");
    setCell_(1,3,"Отклонение"+nbsp+"оси"+nbsp+"ДН от нулевого направления, [град]","Таблица (заголовки граф)");
    setCell_(1,4,"Ширина"+nbsp+"ДН на"+nbsp+"уровне"+nbsp+"минус"+nbsp+"3"+nbsp+"дБм от максимума ДН, [град]","Таблица (заголовки граф)");
    setCell_(1,5,"Уровень боковых лепестков, минус"+nbsp+"[дБ]","Таблица (заголовки граф)");
    // ---
    for (int fr=0; fr < dataTable->freqSize; fr++) {
        setCell_(fr + 2, 1, QString::number(dataTable->freq[fr],'f',1), "Таблица (заголовки граф)");
        setCell_(fr + 2, 2, QString::number(dataTable->gain[fr],'f',0), "Таблица (текст)");
        setCell_(fr + 2, 3, sign_(dataTable->deviation[fr])+ " " + toAngMinSec_(dataTable->deviation[fr]),"Таблица (текст)");
        setCell_(fr + 2, 4, toAngMinSec_(dataTable->beamWidth[fr]), "Таблица (текст)");
        setCell_(fr + 2, 5, QString::number(fabs(dataTable->sidelobeLevel[fr]),'f',2), "Таблица (текст)");
    }
    // ---
    setCell_(dataTable->freqSize + 2,1,"Требования\nтехнич."+nbsp+"условий","Таблица (заголовки граф)");
    setCell_(dataTable->freqSize + 2,2,"не менее\n" + QString::number(dataTable->limits->gain,'f',0),"Таблица (текст справочный)");
    setCell_(dataTable->freqSize + 2,3,"в"+nbsp+"пределах\nдиапазона ± " + toAngMinSec_(dataTable->limits->deviation),"Таблица (текст справочный)");
    setCell_(dataTable->freqSize + 2,4,"не более\n" + toAngMinSec_(dataTable->limits->beamWidth),"Таблица (текст справочный)");
    setCell_(dataTable->freqSize + 2,5,"не более\n" + QString::number(fabs(dataTable->limits->sidelobeLevel),'f',2),"Таблица (текст справочный)");
    // ---
    setCell_(dataTable->freqSize + 3,1,"Предельные проверенные значения","Таблица (заголовки граф)");
    setCell_(dataTable->freqSize + 3,2,QString::number(*dataTable->gainMin,'f',0) + "\n(наименьшее)","Таблица (текст)");
    setCell_(dataTable->freqSize + 3,3,sign_(*dataTable->deviationMax)+ " " + toAngMinSec_(*dataTable->deviationMax) + "\n(наиб. по модулю)","Таблица (текст)");
    setCell_(dataTable->freqSize + 3,4,toAngMinSec_(*dataTable->beamWidthMax) + "\n(наибольшее)","Таблица (текст)");
    setCell_(dataTable->freqSize + 3,5,QString::number(fabs(*dataTable->sidelobeLevelMax),'f',2) + "\n(наибольшее)","Таблица (текст)");
    // ---
    setCell_(dataTable->freqSize + 4,1,"Оценка результатов","Таблица (заголовки граф)");
    setEstCell_(dataTable->freqSize + 4,2,dataTable->estimations->gain,"Таблица (заголовки граф)");
    setEstCell_(dataTable->freqSize + 4,3,dataTable->estimations->deviation,"Таблица (заголовки граф)");
    setEstCell_(dataTable->freqSize + 4,4,dataTable->estimations->beamWidth,"Таблица (заголовки граф)");
    setEstCell_(dataTable->freqSize + 4,5,dataTable->estimations->sidelobeLevel,"Таблица (заголовки граф)");

    delete table_;
}
