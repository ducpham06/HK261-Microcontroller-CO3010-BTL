#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#define BUTTON_1            0       // D7
#define BUTTON_2            1       // D8
#define BUTTON_3            2       // D9
#define BUTTON_4            3       // D10
#define BUTTON_USER         4       // PC13
#define NUM_OF_BUTTONS      5

void button_read(void);             // Scheduler task, every 10 ms

// 1 once per press, then cleared
int isButtonPressed(int index);

// 1 once when held for 1 s, then again every 500 ms while held
int isButtonLongPressed(int index);

#endif /* INC_BUTTON_H_ */
