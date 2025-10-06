#include "include/report/reportDn.h"
#include <QRegularExpression>
#include <QDir>
#include <QDesktopServices>
#include <QObject>

ReportDn::ReportDn(const QString &description, const QString &driverSerialNumber, const QString &remark):
    description_(description), driverSerialNumber_(driverSerialNumber), remark_(remark)
{
    qDebug() << "ReportDn()";
    // Построение графика на отдельной форме
    QObject::connect( this, SIGNAL(drawGraphic(DataDnPlot*)), Graph::getInstance(), SLOT(createFile(DataDnPlot*)));
}

ReportDn::~ReportDn()
{
    qDebug() << "~ReportDn()";
}

void ReportDn::Create(DataDnPlot *dataGraphAzim, DataDnPlot *dataGraphTilt,
                    const DataDnReport *dataTableAzim, const DataDnReport *dataTableTilt)
{
    // Директория и файлы
    QDir dir( QDir::currentPath() + "\\Результаты"+nbsp+"проверок" );
    if (!dir.exists()) { dir.mkpath("."); } // Создание директории, если ещё не существует

    // Создание файла с графиком ДН в азимутальной плоскости
    QString fileAzim = dir.path() + "\\azim.png"; // Имя файла
    if (QFile::exists(fileAzim)) { // Если файл с графиком существует, то ...
        QFile::remove(fileAzim);    // файл уничтожается
    }
    dataGraphAzim->setGraphData(fileAzim, "Диаграмма направленности в азимутальной плоскости", "Угол азимута, градусы");
    emit drawGraphic(dataGraphAzim); // Запрос на создание графика и записи его в файл

    // Создание файла с графиком ДН в плоскости наклона
    QString fileTilt = dir.path() + "\\tilt.png";
    if (QFile::exists(fileTilt)) { // Если файл с графиком существует, то ...
        QFile::remove(fileTilt);    // файл уничтожается
    }
    dataGraphTilt->setGraphData(fileTilt, "Диаграмма направленности в плоскости наклона", "Угол наклона, градусы");
    emit drawGraphic(dataGraphTilt);  // Запрос на создание графика и записи его в файл

    // Формирование имени файла MSWord
    QString fileName = dir.path() + "\\Протокол " + QDateTime::currentDateTime().toString("dd.MM.yyyy hh.mm") + ".docx";
    /*QString fileName = dir.path() + "\\Протокол 0.docx"; // Сначала выбирается имя - Протокол 0.docx
    int i = 0;
    while (QFile::exists(fileName)) { // Пока существует файл с текущим номером ...
        i++; // ... увеличение текущего номера
        fileName = dir.path() + "\\Протокол "+ QString::number(i) +".docx"; // Новое имя
    }*/

    // Отчёт в MSWord
    ::CoInitialize(NULL); // Необходимо для запуска ActiveQt вне потока основной формы
    msWord_= new QAxObject("Word.Application"); // Создание объекта msWord_
    msWord_->querySubObject("Documents")->querySubObject( "Add()" ); // Создание подобъекта Documents. Зачем ???
    doc_ = msWord_->querySubObject("ActiveDocument"); // Создание документа

    //msWord_->setProperty("Visible", true); // Отображение документа в word'е


    // Номера страниц
    doc_->querySubObject( "Sections(1)" )->querySubObject( "Footers(wdHeaderFooterPrimary)" )->querySubObject( "PageNumbers" )->dynamicCall( "Add()" );

    // Поля документа
    QVariant left = msWord_->dynamicCall("CentimetersToPoints(2)");
    QVariant right = msWord_->dynamicCall("CentimetersToPoints(1)");
    QVariant top = msWord_->dynamicCall("CentimetersToPoints(1)");
    QVariant bottom = msWord_->dynamicCall("CentimetersToPoints(1)");
    msWord_->querySubObject("Selection")->querySubObject( "PageSetup" )->setProperty("LeftMargin", left);
    msWord_->querySubObject("Selection")->querySubObject( "PageSetup" )->setProperty("RightMargin", right);
    msWord_->querySubObject("Selection")->querySubObject( "PageSetup" )->setProperty("TopMargin", top);
    msWord_->querySubObject("Selection")->querySubObject( "PageSetup" )->setProperty("BottomMargin", bottom);

    setStyles_(); // Настройка стилей и создание новых стилей в пустом объекте (документе) msWord_

    // Заголовок документа
    para_ = doc_->querySubObject("Content")->querySubObject("paragraphs")->querySubObject("Add()"); // Новый параграф
    para_->querySubObject("Range()")->setProperty("Text","Протокол проверки характеристик диаграммы направленности");
    para_->querySubObject("Range()")->setProperty("Style","Заголовок 1"); // Применение стиля

    // Верхний колонтитул
//    qDebug() << "DifferentFirstPageHeaderFooter" << doc_->querySubObject( "Sections(1)" )->querySubObject( "PageSetup" )->setProperty("DifferentFirstPageHeaderFooter",true);
//    doc_->querySubObject( "Sections(1)" )->querySubObject( "Headers(wdHeaderFooterPrimary)" )->querySubObject( "Range" )->setProperty("Text", "Результаты проверки");

    setObjectDescription_(); // Ввод данных об объекте проверки

    // ФИО
    para_->querySubObject("Range()")->dynamicCall("InsertparagraphAfter()"); // Новый параграф следом
    para_->querySubObject("Range()")->setProperty("Text","\nПроверил: ФИО________________________________________________, подпись ______________");
    para_->querySubObject("Range()")->setProperty("Style","Обычный"); // Применение стиля

    // Название таблицы 1
    para_->querySubObject("Range()")->dynamicCall("InsertparagraphAfter()"); // Новый параграф следом
    para_->querySubObject("Range()")->setProperty("Text","Таблица 1. Результаты проверки в азимутальной плоскости");
    para_->querySubObject("Range()")->setProperty("Style","Таблица (название)"); // Применение стиля Название таблицы

    // Таблица 1
    para_->querySubObject("Range()")->dynamicCall("InsertparagraphAfter()"); // Новый параграф следом
    para_->querySubObject("Range()")->setProperty("Style","Таблица (текст)"); // Применение стиля в пустой таблице
    setTable_(dataTableAzim); // Создание таблицы 1
    para_->querySubObject("Range()")->setProperty("Style","Обычный"); // Применение стиля в абзаце за таблицей

    // Название таблицы 2
    para_->querySubObject("Range()")->dynamicCall("InsertparagraphAfter()"); // Новый параграф следом
    para_->querySubObject("Range()")->setProperty("Text","Таблица 2. Результаты проверки в плоскости наклона");
    para_->querySubObject("Range()")->setProperty("Style","Таблица (название)"); // Применение стиля Название таблицы

    // Таблица 2
    para_->querySubObject("Range()")->dynamicCall("InsertparagraphAfter()"); // Новый параграф следом
    para_->querySubObject("Range()")->setProperty("Style","Таблица (текст)"); // Применение стиля в пустой таблице
    setTable_(dataTableTilt); // Создание таблицы 2
    para_->querySubObject("Range()")->setProperty("Style","Обычный"); // Применение стиля в абзаце за таблицей

    // Вставка в документ графика из файла
    para_->querySubObject("Range()")->dynamicCall("InsertparagraphAfter()"); // Новый параграф следом
    // Загрузка изображения графика в документ
    while (!QFile::exists(fileAzim)) {} // Ожидание создания файла с графиком
    para_->querySubObject("Range()")->querySubObject("InlineShapes")->querySubObject("AddPicture(const QString&)",fileAzim);
    setObjectDescription_(); // Ввод данных об объекте проверки

    // Вставка в документ графика из файла
    para_->querySubObject("Range()")->dynamicCall("InsertparagraphAfter()"); // Новый параграф следом
    // Загрузка изображения графика в документ
    while (!QFile::exists(fileTilt)) {} // Ожидание создания файла с графиком
    para_->querySubObject("Range()")->querySubObject("InlineShapes")->dynamicCall("AddPicture(const QString&)",fileTilt);
    setObjectDescription_(); // Ввод данных об объекте проверки

    // Завершение работы с объектом msWord_
    doc_->dynamicCall("SaveAs(const QString &, int)", fileName); // Сохранение заполненного файла msWord_ (поверх файла с тем же именем)
//    msWord_->setProperty("Visible", true); // Отображение документа в word'е
    doc_->dynamicCall("Close()");
    msWord_->dynamicCall("Quit()");

    delete para_;
    delete doc_;
    delete msWord_;

    // Уничтожение файлов с графиками
    QFile::remove(fileAzim);
    QFile::remove(fileTilt);

    // Открытие документа MSWord с помощью внешней программы
    QDesktopServices::openUrl( QUrl(QUrl::fromLocalFile( fileName )) );
}

void ReportDn::setStyles_()
// Редактирование стилей, используемых в документе
{
    // Стиль заголовка
    QAxObject* h1Style = doc_->querySubObject("Styles(-2)"); // Указатель на стиль Заголовок1
    h1Style->querySubObject("Font")->dynamicCall("SetColor", QColor("black"));
    h1Style->querySubObject("Font")->setProperty("Name", "Times New Roman");
    h1Style->querySubObject("Font")->setProperty("Size", 24);
    h1Style->querySubObject("Font")->setProperty("Bold", true);
    h1Style->querySubObject("paragraphFormat")->setProperty("SpaceBefore", 12);
    h1Style->querySubObject("paragraphFormat")->setProperty("SpaceAfter", 12);
    delete h1Style;

    // Стиль простого текста
    QAxObject* normalStyle = doc_->querySubObject("Styles(-1)"); // Указатель на шрифт стиля Обычный
    normalStyle->querySubObject("Font")->setProperty("Name", "Times New Roman");
    normalStyle->querySubObject("Font")->setProperty("Size", 10);
    normalStyle->querySubObject("Font")->setProperty("Bold", false);
    normalStyle->querySubObject("paragraphFormat")->setProperty("SpaceBefore", 0);
    normalStyle->querySubObject("paragraphFormat")->setProperty("SpaceAfter", 0);
    delete normalStyle;

    // Стиль заголовка таблицы
    QAxObject* hTableStyle = doc_->querySubObject("Styles(-158)"); // Указатель на шрифт стиля Заголовок1
    hTableStyle->querySubObject("Font")->setProperty("Name", "Times New Roman");
    hTableStyle->querySubObject("Font")->setProperty("Size", 10);
    hTableStyle->querySubObject("Font")->setProperty("Bold", true);
    hTableStyle->querySubObject("paragraphFormat")->setProperty("SpaceBefore", 12);
    hTableStyle->querySubObject("paragraphFormat")->setProperty("SpaceAfter", 6);
    delete hTableStyle;

    // Создание новых стилей
    QAxObject* newStyle;

    // Стиль Таблица (название)
    newStyle = doc_->querySubObject("Styles")->querySubObject("Add(Name)","Таблица (название)");
    newStyle->querySubObject("Font")->setProperty("Name", "Times New Roman");
    newStyle->querySubObject("Font")->setProperty("Size", 10);
    newStyle->querySubObject("Font")->setProperty("Bold", true);
    newStyle->querySubObject("paragraphFormat")->setProperty("SpaceBefore", 12);
    newStyle->querySubObject("paragraphFormat")->setProperty("SpaceAfter", 6);

    // Стиль Таблица (заголовки граф)
    newStyle = doc_->querySubObject("Styles")->querySubObject("Add(Name)","Таблица (заголовки граф)");
    newStyle->querySubObject("Font")->setProperty("Name", "Times New Roman");
    newStyle->querySubObject("Font")->setProperty("Size", 10);
    newStyle->querySubObject("Font")->setProperty("Bold", true);
    newStyle->querySubObject("paragraphFormat")->setProperty("SpaceBefore", 0);
    newStyle->querySubObject("paragraphFormat")->setProperty("SpaceAfter", 0);

    // Стиль Таблица (текст)
    newStyle = doc_->querySubObject("Styles")->querySubObject("Add(Name)","Таблица (текст)");
    newStyle->querySubObject("Font")->setProperty("Name", "Times New Roman");
    newStyle->querySubObject("Font")->setProperty("Size", 11);
    newStyle->querySubObject("Font")->setProperty("Bold", false);
    newStyle->querySubObject("paragraphFormat")->setProperty("SpaceBefore", 0);
    newStyle->querySubObject("paragraphFormat")->setProperty("SpaceAfter", 0);
    newStyle->querySubObject("paragraphFormat")->setProperty("Aligment", 2);


    // Стиль Таблица (текст справочный)
    newStyle = doc_->querySubObject("Styles")->querySubObject("Add(Name)","Таблица (текст справочный)");
    newStyle->querySubObject("Font")->setProperty("Name", "Times New Roman");
    newStyle->querySubObject("Font")->setProperty("Size", 11);
    newStyle->querySubObject("Font")->setProperty("Bold", true);
    newStyle->querySubObject("Font")->setProperty("Italic", true);
    newStyle->querySubObject("paragraphFormat")->setProperty("SpaceBefore", 0);
    newStyle->querySubObject("paragraphFormat")->setProperty("SpaceAfter", 0);

    delete newStyle;
}

void ReportDn::setObjectDescription_() {
    // Информация об объекте проверки
    QDateTime dateTime = dateTime.currentDateTime();
    para_->querySubObject("Range()")->dynamicCall("InsertparagraphAfter()"); // Новый параграф следом
    para_->querySubObject("Range()")->setProperty("Text","Дата: " + dateTime.toString("dd.MM.yyyy") + ". Время: "+dateTime.toString("hh:mm")+". "
        + "Объект проверки: " + description_.remove(QRegularExpression(".*Индекс изделия: "))
        + ( ( driverSerialNumber_ != "" && driverSerialNumber_ != "00000" ) ? (", № "+driverSerialNumber_) : "")+".\n"
        + (remark_ != "" ? ("Примечание: "+remark_+'.') : "") );
    para_->querySubObject("Range()")->setProperty("Style","Обычный"); // Применение стиля
}

void ReportDn::setCell_(const int row, const int column, const QString text, const QString style)
{
    QAxObject* cell; // Указатель на конкретную ячейку в таблице
    // Заполнение ячейки
    cell = table_->querySubObject("Cell(Row, Column)" , row, column) ; // Выбор ячейки в table по её номеру
    cell->querySubObject("Range()")->dynamicCall("InsertAfter(Text)", text); // Редактирование текста в ячейке
    cell->querySubObject("Range()")->setProperty("Style", style); // Применение стиля
    delete cell;
}

void ReportDn::setEstCell_(const int row, const int column,  const bool estimate, const QString style)
{
    QAxObject* cell; // Указатель на конкретную ячейку в таблице
    // Заполнение ячейки
    cell = table_->querySubObject("Cell(Row, Column)" , row, column) ; // Выбор ячейки в table по её номеру
    cell->querySubObject("Range()")->setProperty("Style", style); // Применение стиля
    if (estimate) {
        cell->querySubObject("Range()")->dynamicCall("InsertAfter(Text)", "соответствует"+nbsp+"ТУ"); // Редатирование текста в ячейке
    }
    else {
        cell->querySubObject("Range()")->dynamicCall("InsertAfter(Text)", "Не"+nbsp+"соответствует"+nbsp+"ТУ"); // Редатирование текста в ячейке
        cell->querySubObject("Range()")->querySubObject("Shading")->setProperty("BackgroundPatternColor", "wdColorBlack");
    }
    delete cell;
}

QString ReportDn::toAngMinSec_(const double &angDeg)
{
    int angleMin = fabs( round(angDeg * 60) );
    int deg = int(angleMin/60);
    int min = angleMin - deg * 60;
    QString str = QString("%1%2%3%4").arg(deg,2,'f',0,'0').arg("° ")
                                     .arg(min,2,'f',0,'0').arg("'");
    return str;
}

QString ReportDn::sign_(const double &angDeg)
{
    int ang = round(angDeg*60);
    return ang==0 ? "" : ( ang>0 ? "плюс" : "минус");
}
