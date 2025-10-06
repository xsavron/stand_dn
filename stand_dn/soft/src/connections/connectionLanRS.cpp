#include "include/connections/connectionLanRS.h"

ConnectionLanRS::ConnectionLanRS(QString hostName, quint16 port)
    : hostName_(hostName)
    , port_(port)
{
    qDebug() << "ConnectionLanRS()";
    lanSocket_ = new QTcpSocket(this);
}

ConnectionLanRS::~ConnectionLanRS()
{
    lanSocket_->disconnectFromHost();
    delete lanSocket_;
    qDebug() << "~ConnectionLanRS()";
}

bool ConnectionLanRS::isConnected()
{
    try {
        // Проверка статуса соединения
        if ( lanSocket_->state() == QAbstractSocket::ConnectedState ) { // Если соединение установлено, то ...
            return 1; // Положительный выход
        }

        //Если соединение не установлено, то ...

        /*qDebug() << "ConnectionRS getting ip from hostname ...";
        QHostInfo info = QHostInfo::fromName(hostName_); // Поиск ip адреса устройства по его имени hostName_

        if (info.addresses().isEmpty()) { // Если ip адрес не найден, то ...
            qDebug() << "ConnectionRS ip is not found";
            return false; // Отрицательный выход
        }

        //Если ip адрес найден, то ...
        qDebug() << "lanSocket_ ip: " << info.addresses().first().toString();
        lanSocket_->connectToHost(info.addresses().first(), port_); // Попытка установить соединение по ip адресу
    */

        lanSocket_->connectToHost(hostName_, port_); // Создание нового соединения по статическому ip адресу

        // Проверка корректности нового соединения
        if( ! lanSocket_->waitForConnected( connection_timeout_ )) {
            qDebug() << "ConnectionLanRS::isConnected, waitForConnected = false, error: " << lanSocket_->errorString();
            return 0;
        }

        //Если новое соединение установлено и оно корректно работает, то ...
        qDebug() << "ConnectionLanRS,  new connection is opened";
        return 1; // Положительный выход

    } catch (...) {
        qDebug() << "ConnectionLanRS::isConnected catch exeption";
        return 0;
    }
}

QString ConnectionLanRS::io(QString command)
{
    command += "\r\n"; // Добавление признака конца команды
    response_.clear(); // Сброс ответа

    for ( int i = 0; i<10; i++) { // Попытки отправить команду
        if ( try_io( command, i, response_ ) )
            break;
        else
            response_.clear(); // Неудача. Сброс ответа на команду
    }
//    qDebug() << "response_ = [ " << response_ << " ]";
    return response_;
}

int ConnectionLanRS::try_io(QString &command , int &i, QString & resp)
{
    try {
        if ( ! this->isConnected() ){
            qDebug() << "ConnectionLanRS::io, try_io, isConnected = false; try number = " << i+1;
            return 0; // Соединение разорвано
         }

        lanSocket_->write(command.toUtf8()); // Отправка команды в сокет

        if ( ! lanSocket_->waitForBytesWritten( write_timeout_ ) ) {
            qDebug() << "ConnectionLanRS::io, try_io, waitForBytesWritten = false; try number = " << i+1;
            return 0; // Вышло время ожидания подтверждения отправки команды
        }

        if ( ! command.contains('?')) { // Если команда не содержит вопрос, то ответ на неё не предполагается
            return 1; // Успешное завершение передачи команды
        }

        // Приём ответа на команду

        for ( int j = 0; j<10; j++) { // Попытки собрать ответ из кусков
            if ( ! lanSocket_->waitForReadyRead( read_timeout_ ) ) {
                qDebug() << "ConnectionLanRS::io, try_io, waitForReadyRead = false; try number = " << i+1;
                return 0; // Вышло время ожидания ответа
            }

            resp += lanSocket_->readAll(); // Ответ накапливается

            if ( resp.back() =='\n' ) { // Поиск признака конца ответа
                resp = resp.trimmed(); // Отрезание символов конца строки
                return 1; // Получен ответ на отправленную команду
            }
        }
        return 0; // for закончился, а ответ не собрался

    } catch (...) {
        qDebug() << "ConnectionLanRS::io, try_io, catch exeption";
        return 0;
    }
}
