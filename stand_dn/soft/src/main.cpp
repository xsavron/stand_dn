#include <QApplication>
#include <QDir>
#include <typeinfo>
#include <QDebug>
#include "include/ui/mainwindow.h"

// Умный указатель на файл логирования
QScopedPointer<QFile>   m_logFile;

// Опережающее объявляение обработчика логирования
void messageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);


// Главная функция
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QDir dir( QDir::currentPath() + "\\logs" );
    if (!dir.exists()) { dir.mkpath("."); } // Создание директории, если ещё не существует
    QString fileName = dir.path() + "\\log " + QDateTime::currentDateTime().toString("dd.MM.yyyy hh.mm.ss") + ".txt";

    // Устанавливаем файл логирования,
    m_logFile.reset(new QFile( fileName ));
    // Открываем файл логирования
    m_logFile.data()->open(QFile::Append | QFile::Text);
    // Устанавливаем обработчик
    qInstallMessageHandler(messageHandler);

    mw::MainWindow w;
    w.config_widgets();
    w.show();
    return a.exec();
}


// Реализация обработчика логирования
void messageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    // Открываем поток записи в файл
    QTextStream out(m_logFile.data());
    // Записываем дату записи
    out << QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss.zzz ");
    // По типу определяем, к какому уровню относится сообщение
    switch (type)
    {
        case QtInfoMsg:     out << "INF "; break;
        case QtDebugMsg:    out << "DBG "; break;
        case QtWarningMsg:  out << "WRN "; break;
        case QtCriticalMsg: out << "CRT "; break;
        case QtFatalMsg:    out << "FTL "; break;
    }
    // Записываем в вывод категорию сообщения и само сообщение
    out << context.category << ": " << msg << endl;
    out.flush();    // Очищаем буферизированные данные
}
