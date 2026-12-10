#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>

#define SCH_MAX_TASKS       20
#define SCH_INVALID_TASK_ID UINT32_MAX
#define SCH_TICK_MS         10      // Must equal the timer interrupt period

typedef struct {
    void (*pTask)(void);
    uint32_t Delay;                 // Ticks left, relative to the task before it
    uint32_t Period;                // Ticks between runs, 0 = one-shot
    uint8_t RunMe;
    uint32_t TaskID;
} sTask;

void SCH_Init(void);

// DELAY and PERIOD are in ticks (SCH_TICK_MS each). Returns the task ID, 0 if full.
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD);

// Returns 1 if removed, 0 if the ID was not found
uint8_t SCH_Delete_Task(uint32_t taskID);

// Timer interrupt, every tick. Must be O(1).
void SCH_Update(void);

// Main loop
void SCH_Dispatch_Tasks(void);

#endif /* INC_SCHEDULER_H_ */
