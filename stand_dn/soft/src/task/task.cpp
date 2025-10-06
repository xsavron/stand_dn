#include "include/task/task.h"

int Task::driverWasConnected_ = -1;
int Task::instrumentWasConnected_ = -1;

Task::Task(Driver *driver, Instrument *instrument) : driver_(driver), instrument_(instrument)
{
    qDebug() << "Task()";
}

Task::~Task()
{    
    qDebug() << "~Task()";
}

void Task::execute()
// Основная рабочая часть задачи
{
    isFinished_ = false; // Сброс флага принудительного завершения задачи
    instrumentIsRefused = false;

    emit setProgress(0); // Обнуление индикатора
    execute_(); // Запуск основного метода

    if ( !isFinished_ ) {
        // Задача закончилась НЕ принудительно
        emit ended(); // Сигнал в главную форму о самостоятельном (НЕ обязательно упешном) завершении задачи
    }
   emit finished(); // Сигнал потоку, чтобы тот завершился
}

void Task::finish()
// Обработчик запроса на полную остановку задачи
{
    isFinished_ = true; // Флаг полного завершения задачи
}

void Task::getEcho(QString text, QColor color)
// Обработчик запроса на полную остановку задачи
{
    qDebug() << "Task::getEcho";
    Q_UNUSED(text) // Параметр text помечается как неиспользуемый
    Q_UNUSED(color) // Параметр color помечается как неиспользуемый
}

void Task::checkInstrumentConnection_()
// Проверка наличия связи с измерительным прибором
{
    instrumentIsConnected_ = instrument_->checkConnection();

    if (instrumentIsConnected_ != instrumentWasConnected_) { // Если состояние подключения изменилось
        if (instrumentIsConnected_ == true) { // Если ПОДКЛЮЧЕН
            instrumentWasConnected_ = true;
            emit echo("Измерительный прибор подключен.");
        }
        else { // Если НЕ ПОДКЛЮЧЕН
            instrumentWasConnected_ = false;
            emit echo("Нет связи с измерительным прибором. Проверить электропитание и канал связи.", Qt::red);
        }
    }
}

void Task::checkDriverConnection_()
// Проверка наличия связи с приводом
{
    driverIsConnected_ = driver_->checkConnection();

    if (driverIsConnected_ != driverWasConnected_) { // Если состояние подключения изменилось
        if (driverIsConnected_ == true) { // Если ПОДКЛЮЧЕН
            driverWasConnected_ = true;
            emit echo("Привод подключен.");
            emit echoNumber(driver_->getSerial());
        }
        else { // Если НЕ ПОДКЛЮЧЕН
            driverWasConnected_ = false;
            emit echo("Нет связи с антенным приводом. Проверить электропитание и канал связи.", Qt::red);
        }
    }
}

void Task::wait(int counts)
// Задержка выполнения задачи на counts 20-ти миллисекундных интервалов
{
    for (int i=0; i < counts; i++) {
        Sleep(20);
        if (isFinished_) return;
    }
}
