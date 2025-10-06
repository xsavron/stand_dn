#ifndef TASKFINDZEROSANDSAVE_H
#define TASKFINDZEROSANDSAVE_H

#include <QObject>
#include "include/task/taskFindZeros.h"

class TaskFindZerosAndSave : public TaskFindZeros
{
public:
    TaskFindZerosAndSave(Drive *drive, Instrument *instrument);
    ~TaskFindZerosAndSave();

    int execute_();
    void saveZeros_();

public slots:
    void getEcho(QString text, QColor color = Qt::black);
};

#endif // TASKFINDZEROSANDSAVE_H
