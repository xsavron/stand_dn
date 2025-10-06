#include <QMessageBox>
#include <QApplication>
#include "include/task/taskFindZerosAndSave.h"

TaskFindZerosAndSave::TaskFindZerosAndSave(Driver *driver, Instrument *instrument) :
    TaskFindZeros(driver, instrument)
{
    qDebug() << "taskFindZerosAndSave()";

    // Перехватчик сообщений от родительского класса TaskFindZeros
    QObject::connect(this, SIGNAL(echo(QString, QColor)), this, SLOT(getEcho(QString, QColor)));
}

TaskFindZerosAndSave::~TaskFindZerosAndSave()
{
    qDebug() << "~TaskFindZerosAndSave()";
}

int TaskFindZerosAndSave::execute_()
{
    qDebug() << "\n\n" << "taskFindZerosAndSave->execute_() started" << "\n";

    int res = 1;

    if ( !TaskFindZeros::execute_() ) { return 0; }
    if (isFinished_) { return 0; }

    int response;

    emit setProgress( 15 );
    emit requestToOpenSaveMessage(response); // Вызов запроса на сохранение новых параметров
    emit setProgress( 75 );

    switch (response) { // Парсер ответа на запрос о сохранении
    case QMessageBox::Save : // Если "Сохранить"
        driver_->saveRawCenter(azimNewRawCenter_, tiltNewRawCenter_); // Сохранение новых значений
        emit echo("Новые значения параметров СОХРАНЕНЫ в ПЗУ антенного блока.", Qt::blue);
        break;
    case QMessageBox::Cancel: // Если "Отклонить"
        emit echo("Новые значения параметров НЕ СОХРАНЕНЫ.", Qt::blue);
        break;
    }
    emit setProgress( 100 ); Sleep(1300);

    emit setProgress( 15 );
    emit requestToTest(response); // Вызов запроса на тестирование локатора
    emit setProgress( 75 );

    switch (response) { // Парсер ответа на запрос
    case QMessageBox::Ok : // Если "Ok"
        if ( driver_->test() ) { // Наземный тест
            emit echo("Тест пройден успешно.", Qt::blue);
        }
        else {
            emit echo("Тест НЕ пройден.", Qt::red);
        }
        break;
    case QMessageBox::Cancel: // Если "Отклонить"
        emit echo("Тест отменён.", Qt::blue);
        break;
    }

    emit setProgress( 100 ); Sleep(1300);

    qDebug() << "TaskFindZerosAndSave->execute_() finished";

    return res;
}

void TaskFindZerosAndSave::getEcho(QString text, QColor color)
{
    qDebug() << "Task::getEcho";
    Q_UNUSED(text); // Параметр text помечается как неиспользуемый
    Q_UNUSED(color); // Параметр color помечается как неиспользуемый
}


