#ifndef TASKSTANDBYONLY_H
#define TASKSTANDBYONLY_H

#include "include/task/task.h"

class TaskStandbyOnly : public Task
{
public:
    TaskStandbyOnly(Driver *driver, Instrument *instrument);
    ~TaskStandbyOnly();
private:
    int execute_();
};

#endif // TASKSTANDBYONLY_H
