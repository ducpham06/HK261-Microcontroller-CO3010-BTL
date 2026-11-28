#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

// States. Road 1 color _ road 2 color.

// Automatic mode (fsm_automatic)
#define AUTO_RED1_GREEN2    1
#define AUTO_RED1_AMBER2    2
#define AUTO_GREEN1_RED2    3
#define AUTO_AMBER1_RED2    4

// Manual mode (fsm_manual)
#define MAN_RED1_GREEN2     11
#define MAN_RED1_AMBER2     12
#define MAN_GREEN1_RED2     13
#define MAN_AMBER1_RED2     14

// Tuning mode (fsm_tuning)
#define TUNE_RED            21
#define TUNE_AMBER          22
#define TUNE_GREEN          23

// TODO: add states for extra features (e.g. an LCD menu), if any

extern int status;

// Durations in seconds, always time_red = time_amber + time_green
extern int time_red;
extern int time_amber;
extern int time_green;

// Seconds left on each road in automatic mode
extern int countdown1;
extern int countdown2;

// Tuning mode: value being edited (saved only when confirmed)
extern int tune_value;

// Latest DHT20 reading, in tenths (253 = 25.3)
extern int temperature;
extern int humidity;

#endif /* INC_GLOBAL_H_ */
