#ifndef TASK_H
#define TASK_H

#include <QObject>
#include "include/driver/driver.h"
#include "include/instrument/instrument.h"
#include "include/data/dataDnPlot.h"

#include <QDebug> // qDedug()
#include <windows.h> // Sleep()
#include <QColor>

class Task : public QObject
{
    Q_OBJECT

public:    
    Task(Driver *driver = NULL, Instrument *instrument = NULL);
    virtual ~Task();
    static int driverWasConnected_; // Флаг наличия связи с антенным блоком в прошлом
    static int instrumentWasConnected_;  // Флаг наличия связи с измерительным инструментом в прошлом

protected:
    Driver *driver_;
    Instrument *instrument_;
    bool isFinished_;
    bool instrumentIsRefused;
    bool driverIsRefused;
    virtual int execute_() = 0;

    int driverIsConnected_;
    int instrumentIsConnected_;

    void checkDriverConnection_();
    void checkInstrumentConnection_();
    void wait(int counts);

public slots:
    void execute();
    void finish();
    virtual void getEcho(QString text, QColor color = Qt::black);

    signals:
    void echo(QString text, QColor color = Qt::black);// Сигнал для отправки сообщений в главную форму
    void echoNumber(QString number); // Сигнал для отправки в главную форму серийного номера обнаруженного привода
    void setProgress(int); // Сигнал для сдвига индикатора прогресса в гравной форме
    void finished(); // Сигнал о том, что задача завершилась принудительно
    void ended(); // Сигнал о том, что задача завершилась успешно
    void requestToOpenSaveMessage(int &response); //
    void requestToTest(int &response); //

};

#endif // TASK_H
