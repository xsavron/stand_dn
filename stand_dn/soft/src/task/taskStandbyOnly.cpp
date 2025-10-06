#include "include/task/taskStandbyOnly.h"

TaskStandbyOnly::TaskStandbyOnly(Driver *driver, Instrument *instrument)
    : Task(driver, instrument)
{
    qDebug() << "taskStandbyOnly()";
}

TaskStandbyOnly::~TaskStandbyOnly()
{
    if (driver_ != NULL) { delete driver_; };
    if (instrument_ != NULL) { delete instrument_; };
    qDebug() << "~TaskStandbyOnly()";
}

int TaskStandbyOnly::execute_()
{
    qDebug() << "\n\n" << "taskStandbyOnly->execute_() started" << "\n";

    while (!isFinished_) { // Пока не получен запрос на полное завершение задачи ...

        if (driver_ != NULL) {
            checkDriverConnection_(); // ... проверка: существует ли связь с приводом?
        }
        if (instrument_ != NULL) {
            checkInstrumentConnection_();
        }

        wait(10); // Остановка на 50*20 миллисекунд
        qDebug() << "TaskStandbyOnly->execute";
    }

    qDebug() << "TaskStandbyOnly->execute_() finished";

    return 0;
}
