#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define TIMER_CYCLE         10      // timer_run is a 10 ms task

#define TIMER_COUNTDOWN     0       // 1 s countdown in automatic mode
#define TIMER_BLINK         1       // 2 Hz blinking in tuning mode
#define TIMER_MANUAL        2       // Idle timeout in manual mode
#define NUM_OF_TIMERS       3

void setTimer(int index, int duration_ms);
int isTimerExpired(int index);      // 1 once when expired, then cleared
void timer_run(void);               // Scheduler task, every TIMER_CYCLE ms

#endif /* INC_SOFTWARE_TIMER_H_ */
