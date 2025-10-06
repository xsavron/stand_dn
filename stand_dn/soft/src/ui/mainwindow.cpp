#include <QStandardItemModel>
#include "include/ui/mainwindow.h"
#include "ui_mainwindow.h"
#include "include/cfg/instruments.h"
#include "include/cfg/objects.h"
#include "include/cfg/reports.h"
#include "include/cfg/tasks.h"
#include "include/sys/settings.h"

using namespace std;

namespace mw {

static CONFIG _CONFIG;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    _CONFIG = CONFIG::MASTER; // Выбор конфигурации задач и оборудования

    qDebug() << "MainWindow()";
    ui->setupUi(this); // Создание объекта главной формы
    graph_ = Graph::getInstance(); // Создание объекта окна для вывода графиков (невозможно создать в иных потоках)

    resetAllPointers(); // Сброс всех указателей и запуск следующей задачи

    dialog_host_ = new Dialog_host();
    dialog_drive_ = new Dialog_drive();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete dialog_host_;
    delete dialog_drive_;
    qDebug() << "~MainWindow()";
}


// Конфигурация
// Вызывается автоматически в main после создания главного окна
void MainWindow::config_widgets()
{
    config_title();
    config_cbox_task();
    config_cbox_instrument();
    config_cbox_object();
    config_cbox_report();

    switch ( _CONFIG )
    {
    case CONFIG::KDN:
    {
        ui->comboBox_Task->setEnabled(false);
        ui->comboBox_Task->setCurrentIndex(2); // Выбор задачи поумолчанию
        ui->comboBox_Report->setEnabled(false);
        break;
    }
    case CONFIG::IKBO:
    case CONFIG::MASTER:
    {
        ui->comboBox_Task->setEnabled(true);
        break;
    }
    }
}

void MainWindow::config_title()
{
    switch ( _CONFIG )
    {
    case CONFIG::KDN:
    {
        this->setWindowTitle("ПО КДН ТЮКН.90812-04");
        break;
    }
    case CONFIG::IKBO:
    {
        this->setWindowTitle("ПО cтенда ДН ВЩР ИКБО ИМА ТЮКН.92002-04");
        break;
    }
    case CONFIG::MASTER:
    {
        this->setWindowTitle("Stand DNA");
        break;
    }
    }
}

void MainWindow::config_cbox_task()
{
    cfg::set_tasks();
    switch ( _CONFIG )
    {
    case CONFIG::KDN:
    {
        ui->comboBox_Task->addItems( cfg::dna );
        break;
    }
    case CONFIG::IKBO:
    case CONFIG::MASTER:
    {
        ui->comboBox_Task->addItems( cfg::dna );
        ui->comboBox_Task->addItems( cfg::zeros );
        break;
    }
    }
}

void MainWindow::config_cbox_instrument()
{
    cfg::set_instruments();
    ui->comboBox_Instrument->addItems( cfg::instruments );
}

void MainWindow::config_cbox_object()
{
    cfg::set_objects();
    switch ( _CONFIG )
    {
    case CONFIG::KDN:
    {
        ui->comboBox_Drive->addItems( cfg::_A813_106_109 );
        ui->comboBox_Drive->addItems( cfg::_A813M );
        break;
    }
    case CONFIG::IKBO:
    {
        ui->comboBox_Drive->addItems( cfg::_A813SV );
        ui->comboBox_Drive->addItems( cfg::_ARRAY_TUKN_468341 );
        ui->comboBox_Drive->addItems( cfg::_1A813M );
        ui->comboBox_Drive->addItems( cfg::_2A813M );
        ui->comboBox_Drive->addItems( cfg::_1A813SV );
        break;
    }
    case CONFIG::MASTER:
    {
        ui->comboBox_Drive->addItems( cfg::_A813_106_109 );
        ui->comboBox_Drive->addItems( cfg::_A813M );
        ui->comboBox_Drive->addItems( cfg::_A813SV );
        ui->comboBox_Drive->addItems( cfg::_ARRAY_TUKN_468341 );
        ui->comboBox_Drive->addItems( cfg::_1A813M );
        ui->comboBox_Drive->addItems( cfg::_2A813M );
        ui->comboBox_Drive->addItems( cfg::_1A813SV );
        break;
    }
    }
}

void MainWindow::config_cbox_report()
{
    cfg::set_reports();
    ui->comboBox_Report->addItems( cfg::reports );
}

void MainWindow::resetAllPointers()
// Сброс всех указателей
{
    instrumentConnection_ = nullptr;
    driveConnection_ = nullptr;
    instrument_ = nullptr;
    drive_ = nullptr;
    waveguideSwitchConnection_ = nullptr;
    waveguideSwitch_ = nullptr;
    report_ = nullptr;
    task_ = nullptr;
    taskThread_ = nullptr;
}

void MainWindow::info(QString text, QColor color)
// Выдача информации в главную форму
{
    QTextCharFormat format = ui->plainTextEdit->currentCharFormat(); // Текущий формат символов
    format.setForeground(color); // Изменение цвета символов
    ui->plainTextEdit->setCurrentCharFormat(format); // Установка нового формата символов вместо текущего
    ui->plainTextEdit->appendPlainText(text); // Отображение текста
}

void  MainWindow::on_comboBox_Task_currentTextChanged(const QString &arg1)
// Обработчик выпадающего списка задач
{
    qDebug() << "Set task:" << arg1;

    Task::instrumentWasConnected_ = -1;
    Task::driveWasConnected_ = -1;

    const QStandardItemModel* model = dynamic_cast< QStandardItemModel * >( ui->comboBox_Drive->model() );
    QStandardItem* item;

    // Настройка зависимых виджетов
    if (ui->comboBox_Task->currentText() == "") {
        ui->comboBox_Drive->setEnabled(false); // lock drive list
        ui->comboBox_Report->setEnabled(false); // Lock report list
    }
    else
    {
        ui->comboBox_Drive->setEnabled(true); // Unlock drive list
    }

    if (ui->comboBox_Task->currentText().contains("диаграммы направленности"))
    {
        for (int index = 0; index < ui->comboBox_Drive->count(); index++) // Lock some drives in list
        {
            item = model->item( index );
            item->setEnabled(false);
            if ( item->text().contains("А813-0106") || item->text().contains("А813-0109")
                 || item->text().contains(": А813М-")
                 || item->text().contains(": А813СВ") || item->text().contains("ВЩР ТЮКН")
                 || index == 0 ) {
                item->setEnabled(true);
            }
        }
        ui->comboBox_Instrument->setCurrentIndex(1); // Set ZVL-13
        ui->comboBox_Report->setEnabled(true); // Unlock report list
    }
    if (ui->comboBox_Task->currentText().contains("нулей антенны"))
    {
        for (int index = 0; index < ui->comboBox_Drive->count(); index++) // Lock other drives in list
        {
            item = model->item( index );
            item->setEnabled(false);
            if ( item->text().contains(": 1А813М") || item->text().contains(": 2А813М")
                 || item->text().contains(": 1А813СВ") || index == 0 ) {
                item->setEnabled(true);
            }
        }
        ui->comboBox_Instrument->setCurrentIndex(2); // Set SMB-100A
        ui->comboBox_Report->setEnabled(false);  // Lock report list
    }
    ui->comboBox_Drive->setCurrentIndex(0);

    stopAndRunNewTask( standbyOnly ); // Run task
}

void MainWindow::on_comboBox_Instrument_currentTextChanged(const QString &arg1)
// Обработчик выпадающего списка инструментов измерения
{
    qDebug() << "Set instrument:" << arg1;

    Task::instrumentWasConnected_ = -1;
    stopAndRunNewTask( standbyOnly ); // Run task
}

void MainWindow::on_comboBox_Drive_currentTextChanged(const QString &arg1)
// Обработчик выпадающего списка антенных приводов
{
    qDebug() << "Set drive:" << arg1;

    Task::driveWasConnected_ = -1;

    // Настройка зависимого виджета серийного номера
    if (ui->comboBox_Drive->currentText() != "") {
        ui->le_drive_number->setEnabled(true);
    }
    else {
        ui->le_drive_number->setText(""); // Сброс серийного номера
        ui->le_drive_number->setEnabled(false);
    }

    // Настройка зависимого виджета протокола
    if (ui->comboBox_Drive->currentText().isEmpty())
    {
        ui->comboBox_Report->setCurrentIndex(0); // Протокол не задан
    }
    else if ( ui->comboBox_Drive->currentText().contains("ВЩР ТЮКН") ) {
        ui->comboBox_Report->setCurrentIndex(2); // Установка протокола без отклонения ДН от нуля
    }
    else
    {
        ui->comboBox_Report->setCurrentIndex(1); // Установка полного протокола
    }

    stopAndRunNewTask( standbyOnly ); // Run task
}

void MainWindow::on_comboBox_Report_currentTextChanged(const QString &arg1)
{
    qDebug() << "Set report:" << arg1;

    stopAndRunNewTask( standbyOnly ); // Run task
}


void MainWindow::on_pushButton_startTask_clicked()
// Обработчик кнопки pushButton_startTask
{
    qDebug() << "--- pushButton startTask ---";

    ui_is_busy(true);
    bool fail_flag = false;

    // Ошибочные сочетания настроек
    if (ui->comboBox_Task->currentText() == "") {
        info("Вид проверки - не задан.", Qt::red);
        fail_flag = true;
    }
    if (ui->comboBox_Instrument->currentText() == "") {
        info("Измерительный прибор - не задан.", Qt::red);
        fail_flag = true;
    }
    if (ui->comboBox_Drive->currentText() == "") {
        info("Объект проверки - не задан.", Qt::red);
        fail_flag = true;
    }
    if (ui->comboBox_Report->currentText() == "") {
        info("Вид протокола - не задан.", Qt::red);
        fail_flag = true;
    }

    if (fail_flag) {
        ui_is_busy(false);
        return;
    }

    // Допустимые сочетания настроек
    if ( ui->comboBox_Task->currentText().contains("Проверка характ") ) {
        stopAndRunNewTask( controlDN );
    }
    if ( ui->comboBox_Task->currentText().contains("Настройка характ") ) {
        stopAndRunNewTask( adjustmentDN );
    }
    if ( ui->comboBox_Task->currentText().contains("Проверка нулей") ) {
        stopAndRunNewTask( controlZeros );
    }
    if ( ui->comboBox_Task->currentText().contains("Настройка нулей") ) {
        stopAndRunNewTask( adjustmentZeros );
    }

    info("\nВыполняется: " + ui->comboBox_Task->currentText() + '.', Qt::blue);
}

void MainWindow::on_pushButton_stopTask_clicked()
// Обработчик кнопки pushButton_stopTask принудительного выхода из задачи (с потерей результата)
{
    ui->pushButton_stopTask->setEnabled(false); // Запирание кнопки от повторного нажатия
    info("Проверка остановлена пользователем.", Qt::blue);
    stopAndRunNewTask( standbyOnly );
    ui_is_busy(false);
}

void MainWindow::task_ended()
// Обработчик самостоятельного выхода из задачи (с результатом или с потерей результата)
{
    runNewTask_( standbyOnly );
    ui_is_busy(false);
}

void MainWindow::ui_is_busy(bool enable)
{
    ui->pushButton_stopTask->setEnabled(enable);
    ui->pushButton_startTask->setEnabled(!enable);
    ui->menu_bar->setEnabled(!enable);
    ui->frame_cboxes->setEnabled(!enable);
    ui->le_drive_number->setEnabled(!enable);
}

void MainWindow::initInstrument()
// Инициализация инструмента и его интерфейса
{
    // Выбор инструмента измерения
    if ( ui->comboBox_Instrument->currentText() == "" ) {
        qDebug() << "No Instrument";
        return;
    }

    QStringList host;
    QString ip;
    int port;

    if ( ui->comboBox_Instrument->currentText().contains("ZVL-13") ) {
        host = sys::settings::get_host_zvl_13().split(":");
        ip = host.at(0);
        port = host.at(1).toInt();
        instrumentConnection_ = new ConnectionLanRS(ip, port);
        instrument_ = new ZVL13(instrumentConnection_);
        return;
    }
    if ( ui->comboBox_Instrument->currentText().contains("SMB-100A") ) {
        host = sys::settings::get_host_smb_100a().split(":");
        ip = host.at(0);
        port = host.at(1).toInt();
        instrumentConnection_ = new ConnectionLanRS(ip, port);
        instrument_ = new SMB100A(instrumentConnection_);
        return;
    }
}

void MainWindow::initDrive()
// Инициализация антенного привода и его интерфейса
{
    // Выбор антенного привода
    if ( ui->comboBox_Drive->currentText() == "" ) {
        qDebug() << "No Drive";
        return;
    }

    if ( ui->comboBox_Drive->currentText().contains(": А813-")
         || ui->comboBox_Drive->currentText().contains("ТЮКН.468341.040") )
    {
        driveConnection_ = new ConnectionComBU("com1");
        drive_ = new Kontur_A813(driveConnection_);
        return;
    }

    if ( ui->comboBox_Drive->currentText().contains(": А813М-")
         || (ui->comboBox_Drive->currentText().contains("ВЩР ТЮКН") && !ui->comboBox_Drive->currentText().contains("ТЮКН.468341.040")) )
    {
        driveConnection_ = new ConnectionComTechnology("com2");
        drive_ = new Kontur_A813M(driveConnection_);
        return;
    }

    if ( ui->comboBox_Drive->currentText().contains(": 1А813М-") ) {
        driveConnection_ = new ConnectionComUSB("com3", 115200);
        drive_ = new Kontur_1A813M(driveConnection_);
        return;
    }

    if ( ui->comboBox_Drive->currentText().contains(": 2А813М-") ) {
        driveConnection_ = new ConnectionComUSB("com3", 115200);
        drive_ = new Kontur_2A813M(driveConnection_);
        return;
    }

    if ( ui->comboBox_Drive->currentText().contains(": А813СВ") ) {
        driveConnection_ = new ConnectionComUSB("com3", 921600);
        drive_ = new Kontur_A813SV(driveConnection_);
        return;
    }

    if ( ui->comboBox_Drive->currentText().contains(": 1А813СВ") ) {
        driveConnection_ = new ConnectionComUSB("com3", 921600);
        drive_ = new Kontur_1A813SV(driveConnection_);
        return;
    }
}

void MainWindow::initWaveguideSwitch()
// Инициализация волноводного переключателя и его интерфейса
{
    // Управление волноводным переключателем выполняется через интерфейс локатора Контур-10Ц
    if( dynamic_cast< ConnectionComBU* >(driveConnection_.data()) ) { // Если тип driveConnection_ приводится к ConnectionComBU, то ...
        waveguideSwitchConnection_ = driveConnection_;
    }
    else {
        waveguideSwitchConnection_ = new ConnectionComBU("com1");
    }
    waveguideSwitch_ = new WaveguideSwitch(waveguideSwitchConnection_);
}

void MainWindow::initReport()
{
    if ( ui->comboBox_Report->currentText().contains("без отклонений") ) {
        report_ = new reportDnWithoutZeros(ui->comboBox_Drive->currentText(),
                                           ui->le_drive_number->text(),
                                           ui->le_remark->text()); // Инициализация отчета
    }
    if ( ui->comboBox_Report->currentText().contains("полный") ) {
        report_ = new ReportDnComplete(ui->comboBox_Drive->currentText(),
                                       ui->le_drive_number->text(),
                                       ui->le_remark->text()); // Инициализация отчета
    }
}


void MainWindow::stopAndRunNewTask(const TaskName &taskName)
{
    if( taskThread_ != nullptr ) {
        qDebug() << "MainWindow::stopAndRunNewTask, emit signal to finish current task\n";
        emit finishTask(); // Сигнал на полное завершение текущей задачи
    }

    runNewTask_(taskName);
}

void MainWindow::waitFinish()
{
    // Проверка, завершилась ли текущая задача и ожидание завершения
    while(taskThread_ != nullptr) {
        qApp->processEvents(); /* Проталкивается очередь сигналов */
        emit finishTask();
        Sleep(50);
    }
    qDebug() << "MainWindow::waitFinish, taskThread_ is destroyed";
}

void MainWindow::runNewTask_(const TaskName &taskName)
// Запуск новой задачи
{
    ui->progressBar-> setValue(0); // Сброс индикатора прогресса

    waitFinish();

    qDebug() << "\nMainWindow::runNewTask_, " << TaskNameInfo[taskName];

    // Выбор задачи
    switch(taskName) {
    case stopAll:
        // Do nothing
        return;
    case standbyOnly: // Только режим ожидания с опросом выбранного привода
        initDrive();
        initInstrument();
        task_ = new TaskStandbyOnly(drive_, instrument_);
        break;

    case controlDN: // Контроль характеристик диаграммы направленности
        initDrive();
        initInstrument();
        initWaveguideSwitch();
        initReport();
        task_ = new TaskControlDn(drive_, instrument_, waveguideSwitch_, report_, ui->comboBox_Drive->currentText());
        break;

    case adjustmentDN: // Настройка характеристик диаграммы направленности
        initDrive();
        initInstrument();
        initWaveguideSwitch();
        initReport();
        task_ = new TaskAdjustmentDN(drive_, instrument_, waveguideSwitch_, report_, ui->comboBox_Drive->currentText());
        break;

    case controlZeros: // Контроль "нулей" радара
        initDrive();
        initInstrument();
        task_ = new TaskFindZeros(drive_, instrument_);
        break;

    case adjustmentZeros: // Настройка "нулей" радара
        initDrive();
        initInstrument();
        task_ = new TaskFindZerosAndSave(drive_, instrument_);
        break;
    }

    // Создание объекта потока для параллельного выполнения заданной задачи
    taskThread_ = new QThread();

    // Передача новой задачи и её компонентов (необходимых классов) в отдельный поток
    if (driveConnection_) { driveConnection_->moveToThread(taskThread_); } // Соединение с приводом
    if (drive_) { drive_->moveToThread(taskThread_); } // Привод
    if (instrumentConnection_) { instrumentConnection_->moveToThread(taskThread_); } // Соединение с измерительным прибором
    if (instrument_) { instrument_->moveToThread(taskThread_); } // Измерительный прибор
    if (waveguideSwitchConnection_) { waveguideSwitchConnection_->moveToThread(taskThread_); } // Соединение с волноводным переключателем
    if (waveguideSwitch_) {waveguideSwitch_->moveToThread(taskThread_);}
    if (report_) {report_->moveToThread(taskThread_);} // Отчет (при наличии отчета в задаче)

    task_->moveToThread(taskThread_); // Задача

    connectTask_(); // Установка программных связей типа SIGNAL - SLOT
    taskThread_->start(); // Запуск потока задачи
}

void MainWindow::connectTask_()
// Создание нового потока для исполнения новой задачи
{
    // Поток taskThread_ запускает task_::execute
    QObject::connect(taskThread_, SIGNAL(started()), task_, SLOT(execute()));

    // Полная остановка задачи
    QObject::connect(this, SIGNAL(finishTask()), task_, SLOT(finish()), Qt::DirectConnection); // По сигналу

    // Вызов остановки потока, когда остановлена задача
    QObject::connect(task_, SIGNAL(finished()), task_, SLOT(deleteLater()));
    QObject::connect(task_, SIGNAL(destroyed()), taskThread_, SLOT(quit()));
    QObject::connect(taskThread_, SIGNAL(finished()), taskThread_, SLOT(deleteLater()));

    // Вызов сброса всех указателей после остановки потока
    QObject::connect(taskThread_, SIGNAL(destroyed(QObject*)), this, SLOT(resetAllPointers()));

    QObject::connect(task_, SIGNAL(destroyed()), this, SLOT(test()));


    // Приём информации для отображения в главной форме
    QObject::connect(task_, SIGNAL(echo(QString, QColor)), this, SLOT(info(QString, QColor)));
    QObject::connect(task_,SIGNAL(setProgress(int)), this, SLOT(setProgress(int)));
    QObject::connect(task_,SIGNAL(echoNumber(QString)), this, SLOT(setDriveNumber(QString)));

    QObject::connect(task_,SIGNAL(requestToOpenSaveMessage(int&)), this, SLOT(openSaveMessage(int&)), Qt::BlockingQueuedConnection);
    QObject::connect(task_,SIGNAL(requestToTest(int&)), this, SLOT(openTestMessage(int&)), Qt::BlockingQueuedConnection);

    // Оповещения в главную форму о завершении задачи
    QObject::connect(task_, SIGNAL(ended()), this, SLOT(task_ended()) );
}

void MainWindow::test()
// Тестовый слот, иногда используется для отладки
{
    //qDebug() << "TEST";
}

void MainWindow::setProgress(int value)
// Обработка индикатора progressBar
{
    ui->progressBar-> setValue(value);
}

void MainWindow::openSaveMessage(int &result)
// Открытие окна сохранения нулей
{
    // Создание экземпляра сообщения
    QMessageBox msgBox;
    // Заголовок окна
    msgBox.setWindowTitle("Настройка антенного блока");
    // Заголовок сообщения
    msgBox.setText("Вы можете сохранить новые значения параметров\n"
                   "ant.azim.center и ant.azim.center в ПЗУ антенного блока.");
    // Основное сообщение Message Box
    msgBox.setInformativeText("Сохранить?");
    // Стандартные кнопки
    msgBox.setStandardButtons(QMessageBox::Save | QMessageBox::Cancel);
    // На какой кнопке фокусироваться по умолчанию
    msgBox.setDefaultButton(QMessageBox::Cancel);
    // Тип иконки сообщения
    msgBox.setIcon(QMessageBox::Question);
    // Положение окна сообщения
    msgBox.move(this->x() + this->width()/4, this->y() + 110);
    // Запуск сообщения. После выполнения, в result будет лежать значение кнопки,
    // на которую нажали - это необходимо для дальнейшей обработки событий
    result = msgBox.exec();
}

void MainWindow::openTestMessage(int &result)
// Открытие окна проведения теста
{
    // Создание экземпляра сообщения
    QMessageBox msgBox;
    // Заголовок окна
    msgBox.setWindowTitle("Настройка антенного блока");
    // Заголовок сообщения
    msgBox.setText("Вы можете провести самотестирование антенного блока.");
    // Основное сообщение Message Box
    msgBox.setInformativeText("Запустить тест?");
    // Стандартные кнопки
    msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    // На какой кнопке фокусироваться по умолчанию
    msgBox.setDefaultButton(QMessageBox::Cancel);
    // Тип иконки сообщения
    msgBox.setIcon(QMessageBox::Question);
    // Положение окна сообщения
    msgBox.move(this->x() + this->width()/4, this->y() + 120);
    // Запуск сообщения. После выполнения, в result будет лежать значение кнопки,
    // на которую нажали - это необходимо для дальнейшей обработки событий
    result = msgBox.exec();
}

void MainWindow::set_drive_number(QString number)
{
    if (number.length() == 6)
    {
        number.chop(1); // Без последнего символа
    }
    ui->le_drive_number->setText( number );
}

void MainWindow::closeEvent(QCloseEvent *event)
// Обработкчи закрытия главной формы
{
    stopAndRunNewTask( stopAll ); // Запрос на полное завершение текущей задачи
    Q_UNUSED(event) // Параметр event помечается как неиспользуемый
}

void MainWindow::on_action_exit_triggered()
{
    this->close();
}

void MainWindow::on_action_host_triggered()
{
    dialog_host_->open();
}

void MainWindow::on_action_drive_triggered()
{
     dialog_drive_->open();
}

}
