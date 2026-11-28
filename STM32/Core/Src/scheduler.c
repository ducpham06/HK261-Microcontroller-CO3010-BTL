#include "main.h"
#include "scheduler.h"

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t SCH_count = 0;

void SCH_Init(void) {
    // TODO: clear all slots, SCH_count = 0
    SCH_count = 0;
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD) {
    // TODO: keep the list sorted by run time, each Delay relative to the task before it:
    //   walk the list subtracting Delays while DELAY >= task.Delay (equal delays keep add order),
    //   insert, then subtract the new Delay from the task right after it.
    //   Give each task a unique non-zero TaskID. Return 0 if the list is full.
    (void)pFunc;
    (void)DELAY;
    (void)PERIOD;
    (void)SCH_tasks_G;
    return 0;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    // TODO: find the task, add its Delay to the task after it, remove it, shift/unlink the rest
    (void)taskID;
    return 0;
}

void SCH_Update(void) {
    // TODO: O(1) - only the first task:
    //   if (SCH_count == 0) return;
    //   if (SCH_tasks_G[0].Delay > 0) SCH_tasks_G[0].Delay--;
    //   if (SCH_tasks_G[0].Delay == 0) SCH_tasks_G[0].RunMe = 1;
}

void SCH_Dispatch_Tasks(void) {
    // TODO: while the first task is due (RunMe = 1, or Delay = 0 behind a task that just ran):
    //   run it, remove it from the head, re-add it with Delay = Period if Period > 0
    //   (one-shot when Period = 0). Also run the next task if its Delay is 0 - several tasks
    //   can be due on the same tick. Protect list changes from SCH_Update (interrupt).
}
