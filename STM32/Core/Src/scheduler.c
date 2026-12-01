#include "main.h"
#include "scheduler.h"

// Tasks sorted by run time. Each Delay is relative to the task before it,
// so SCH_Update only has to look at SCH_tasks_G[0].
static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t SCH_count = 0;
static uint32_t SCH_next_id = 1;

// Task being run by SCH_Dispatch_Tasks (it is not in the array while it runs)
static uint32_t SCH_running_id = 0;
static uint8_t SCH_running_deleted = 0;

// Put a task in its place. Called with interrupts disabled.
// Equal run times keep the order the tasks were added in.
static uint8_t SCH_Insert(void (*pFunc)(void), uint32_t delay, uint32_t period, uint32_t id) {
    if (SCH_count >= SCH_MAX_TASKS) return 0;

    uint32_t i = 0;
    while (i < SCH_count && delay >= SCH_tasks_G[i].Delay) {
        delay -= SCH_tasks_G[i].Delay;
        i++;
    }

    for (uint32_t j = SCH_count; j > i; j--) {
        SCH_tasks_G[j] = SCH_tasks_G[j - 1];
    }

    SCH_tasks_G[i].pTask = pFunc;
    SCH_tasks_G[i].Delay = delay;
    SCH_tasks_G[i].Period = period;
    SCH_tasks_G[i].TaskID = id;
    // Due now if nothing is left to wait for: first in line, or right behind a due task.
    // Without this, a DELAY 0 task would use up the next tick and delay every task behind it.
    SCH_tasks_G[i].RunMe = (delay == 0 && (i == 0 || SCH_tasks_G[i - 1].RunMe));
    SCH_count++;

    // The task behind it now runs `delay` ticks later than the new one
    if (i + 1 < SCH_count) SCH_tasks_G[i + 1].Delay -= delay;
    return 1;
}

// Remove the task at index i. Called with interrupts disabled.
static void SCH_Remove(uint32_t i) {
    uint32_t next = i + 1;
    if (next < SCH_count) SCH_tasks_G[next].Delay += SCH_tasks_G[i].Delay;

    // A due task leaves: the next one is due too if it runs at the same time
    if (next < SCH_count && SCH_tasks_G[i].RunMe && SCH_tasks_G[next].Delay == 0) SCH_tasks_G[next].RunMe = 1;

    for (uint32_t j = i; j + 1 < SCH_count; j++) {
        SCH_tasks_G[j] = SCH_tasks_G[j + 1];
    }
    SCH_count--;
}

void SCH_Init(void) {
    __disable_irq();
    SCH_count = 0;
    SCH_next_id = 1;
    SCH_running_id = 0;
    SCH_running_deleted = 0;
    __enable_irq();
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD) {
    if (pFunc == 0) return 0;

    __disable_irq();
    uint32_t id = SCH_next_id;
    uint8_t added = SCH_Insert(pFunc, DELAY, PERIOD, id);
    SCH_next_id += added;
    __enable_irq();

    if (!added) return 0;   // Array full
    return id;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == 0) return 0;

    // A task deleting itself while it runs: just do not add it back
    if (taskID == SCH_running_id) {
        SCH_running_deleted = 1;
        return 1;
    }

    __disable_irq();
    uint32_t i = 0;
    while (i < SCH_count && SCH_tasks_G[i].TaskID != taskID) i++;
    uint8_t found = (i < SCH_count);
    if (found) SCH_Remove(i);
    __enable_irq();

    return found;
}

// O(1): only the first task is touched
void SCH_Update(void) {
    if (SCH_count == 0) return;
    if (SCH_tasks_G[0].Delay > 0) SCH_tasks_G[0].Delay--;
    if (SCH_tasks_G[0].Delay == 0) SCH_tasks_G[0].RunMe = 1;
}

void SCH_Dispatch_Tasks(void) {
    while (SCH_count > 0 && SCH_tasks_G[0].RunMe) {
        __disable_irq();
        sTask task = SCH_tasks_G[0];
        SCH_Remove(0);
        __enable_irq();

        SCH_running_id = task.TaskID;
        SCH_running_deleted = 0;
        task.pTask();
        SCH_running_id = 0;

        if (task.Period == 0 || SCH_running_deleted) continue;    // One-shot or deleted: done

        __disable_irq();
        SCH_Insert(task.pTask, task.Period, task.Period, task.TaskID);
        __enable_irq();
    }
}
