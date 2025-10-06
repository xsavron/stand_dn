#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "include/report/graph.h"
#include <QThread>
#include "include/task/task.h"
#include "include/driver/driver.h"
#include "include/instrument/instrument.h"
#include "include/report/reportDn.h"
#include "include/connections/connection.h"
#include "include/switch/waveguideSwitch.h"
#include <QColor>

#include <QPointer>

#include "include/instrument/zvl13.h"
#include "include/instrument/smb100a.h"
#include "include/driver/kontur_a813.h"
#include "include/driver/kontur_a813m.h"
#include "include/driver/kontur_1a813m.h"
#include "include/driver/kontur_2a813m.h"
#include "include/driver/kontur_a813sv.h"
#include "include/driver/kontur_1a813sv.h"
#include "include/connections/connectionComBU.h"
#include "include/connections/connectionComTechnology.h"
#include "include/connections/connectionComUSB.h"
#include "include/connections/connectionLanRS.h"
#include "include/task/taskAdjustmentDN.h"
#include "include/task/taskControlDN.h"
#include "include/task/taskFindZeros.h"
#include "include/task/taskFindZerosAndSave.h"
#include "include/task/taskStandbyOnly.h"
#include "include/report/reportDnComplete.h"
#include "include/report/reportDnWithoutZeros.h"
#include "dialog_host.h"
#include "dialog_driver.h"

#include <QDebug> // qDedug()
#include <QMessageBox>

#include <iostream>

static const char* TaskNameInfo[]
{
    "stopAll",
    "standbyOnly",
    "controlDN",
    "adjustmentDN",
    "controlZeros",
    "adjustmentZeros"
};

namespace Ui {
class MainWindow;
}

namespace mw {

enum class CONFIG
{
    MASTER=0,
    KDN,
    IKBO
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    void config_widgets();

public slots:
    void info(QString text, QColor color = Qt::black); // Выдача информации в главную форму
    void setDriverNumber(QString number);

signals:
    void finishTask(); // Запрос на полное завершение текущей задачи

private:
    Ui::MainWindow *ui;
    Graph *graph_;
    QThread *taskThread_;
    Task *task_;
    ReportDn *report_;
    //ReportMonocle *reportMonocle_;
    Driver *driver_;    
    QPointer<Connection> driverConnection_;

    Instrument *instrument_;
    QPointer<Connection> instrumentConnection_;

    WaveguideSwitch *waveguideSwitch_;
    QPointer<Connection> waveguideSwitchConnection_;

    Dialog_host *dialog_host_;
    Dialog_driver *dialog_driver_;

    enum TaskName // Выполняемые задачи
    {
        stopAll, // Остановить выполнение всех задач
        standbyOnly, // Ожидание
        controlDN, // Контроль характеристик диаграммы направленности
        adjustmentDN, // Настройка характеристик диаграммы направленности
        controlZeros, // Контроль "нулей" радара
        adjustmentZeros // Настройка "нулей" радара
    };

    void config_title();
    void config_cbox_task();
    void config_cbox_instrument();
    void config_cbox_object();
    void config_cbox_report();
    void initDriver(); // Инициализация антенного привода и его интерфейса
    void initInstrument(); // Инициализация инструмента измерения и его интерфейса
    void initWaveguideSwitch(); // Инициализация волноводного переключателя и его интерфейса
    void initReport(); // Инициализация отчета надлежащего вида

    void connectTask_(); // Создание нового потока для исполнения новой задачи
    void closeEvent(QCloseEvent *event); // Переопределение виртуального обработчика закрытия главного окна

    void ui_is_busy(bool enable);

private slots:
    void waitFinish();
    void stopAndRunNewTask(const TaskName &taskName);
    void resetAllPointers(); // Сброс всех указателей
    // Настройка выпадающих списков по умолчанию

    void runNewTask_(const TaskName &taskName); // Создание новой задачи

    void on_comboBox_Task_currentTextChanged(const QString &arg1);
    void on_comboBox_Instrument_currentTextChanged(const QString &arg1);
    void on_comboBox_Driver_currentTextChanged(const QString &arg1);
    void on_comboBox_Report_currentTextChanged(const QString &arg1);
    void on_pushButton_startTask_clicked(); // Обработчик кнопки "Начать проверку"
    void on_pushButton_stopTask_clicked(); // Обработчик кнопки "Остановить проверку"
    void setProgress(int); // Установка значения в progressBar
    void openSaveMessage(int &result); // Открытие окна сохранения нулей
    void openTestMessage(int &result); // Открытие окна самотестирования

    void test();
    void task_ended();

    void on_action_exit_triggered();
    void on_action_host_triggered();
    void on_action_driver_triggered();
};

}

#endif // MAINWINDOW_H
