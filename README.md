# CO3009 BTL – Two-road traffic light on XNUCLEO-F103RB

Group: [XX] · Class: [L0x] · Members: [Name – Student ID], [Name – Student ID], [Name – Student ID]

Traffic light for a two-road intersection on the XNUCLEO-F103RB (STM32F103RB), with automatic,
manual and tuning modes, DHT20 temperature/humidity on an I2C LCD, all running on an O(1)
cooperative scheduler.

## Features

| Mode | What it does | Buttons |
|---|---|---|
| Automatic | [Red – Green – Amber cycle on both roads with set durations] | [...] |
| Manual | [Change the light state with a button] | [...] |
| Tuning | [Change red / amber / green durations; shown on the LCD] | [...] |
| Environment | [Temperature and humidity from DHT20 every .. s on the LCD] | – |

State after power-on/reset: [AUTO_RED1_GREEN2, durations 5 / 2 / 3 s].

## Hardware

| Device | Arduino pin | STM32 pin | GPIO mode | User Label |
|---|---|---|---|---|
| Traffic light 1 | D3, D4 | [Pxx, Pxx] | Output push-pull | TL1_A, TL1_B |
| Traffic light 2 | D5, D6 | [Pxx, Pxx] | Output push-pull | TL2_A, TL2_B |
| Buttons 1, 2 | D7, D8 | [Pxx, Pxx] | Input, [pull-?] | BTN_1, BTN_2 |
| Buttons 3, 4 | D9, D10 | [Pxx, Pxx] | Input, [pull-?] | BTN_3, BTN_4 |
| On-board LED / USER button | – | PA5, PC9 / PC13 | Output / Input | [...] |
| DHT20, LCD | I2C slot | [SCL, SDA] | I2C1 | [0x38, 0x..] |

Signal combination for each light module (from testing):

| A | B | Light |
|---|---|---|
| 0 | 0 | [...] |
| 0 | 1 | [...] |
| 1 | 0 | [...] |
| 1 | 1 | [...] |

## Folder structure

```
Core/
├── Inc/  global.h  scheduler.h  software_timer.h  button.h  traffic_light.h
│         dht20.h  lcd.h  fsm_automatic.h  fsm_manual.h  fsm_tuning.h
└── Src/  the matching .c files, plus the CubeMX files (main.c, stm32f1xx_it.c, ...)
<project>.ioc
README.md
```

| Layer | Files | Rule |
|---|---|---|
| Application | `fsm_automatic`, `fsm_manual`, `fsm_tuning`, `global` | No HAL calls |
| Scheduler | `scheduler` | `SCH_Update` is O(1), one-shot tasks supported |
| Modules | `software_timer`, `button`, `traffic_light`, `dht20`, `lcd` | Only place (with `main.c`) that calls HAL |

## Tasks

Tick = 10 ms (TIM2: PSC [..], ARR [..] at f_TIM = [..] MHz). Delay and period are in ticks.

| Task | Delay | Period | Job |
|---|---|---|---|
| `timer_run` | 0 | 1 | Software timers |
| `button_read` | 0 | 1 | Debounce buttons |
| `fsm_automatic_run` | 0 | 1 | Automatic mode |
| `fsm_manual_run` | 0 | 1 | Manual mode |
| `fsm_tuning_run` | 0 | 1 | Tuning mode |
| `dht20_trigger` | [..] | [200] | Start a DHT20 measurement |
| `dht20_read` | [8] | 0 (one-shot) | Read the result, added by `dht20_trigger` |
| [LCD refresh] | [..] | [..] | [...] |

`main.c` (only inside `USER CODE` blocks):

```c
/* USER CODE BEGIN Includes */
#include "scheduler.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "lcd.h"
#include "dht20.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"

/* USER CODE BEGIN 2 */
SCH_Init();
lcd_init();
dht20_init();
traffic_set(1, RED);                    // Start in AUTO_RED1_GREEN2 (see global.c)
traffic_set(2, GREEN);
setTimer(TIMER_COUNTDOWN, 1000);
SCH_Add_Task(timer_run, 0, 1);
SCH_Add_Task(button_read, 0, 1);
SCH_Add_Task(fsm_automatic_run, 0, 1);
SCH_Add_Task(fsm_manual_run, 0, 1);
SCH_Add_Task(fsm_tuning_run, 0, 1);
SCH_Add_Task(dht20_trigger, 0, 200);
HAL_TIM_Base_Start_IT(&htim2);

/* USER CODE BEGIN 3 */  (inside while (1))
SCH_Dispatch_Tasks();

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
  if (htim->Instance != TIM2) return;
  SCH_Update();
}
```

## Build and flash

1. `git clone https://github.com/<account>/<repo>.git`
2. STM32CubeIDE → File → Open Projects from File System → select the project folder.
3. Check the `.ioc`: board **NUCLEO-F103RB**, **SYS → Debug = Serial Wire**, TIM2 interrupt enabled in NVIC.
4. Build (Ctrl + B), then Run to flash the board.

## Operation

[Start-up state, which button changes mode, how to step lights in manual mode, how to edit and save
durations, what the LCD shows in each mode.]

Demo video: [https://...]

## Submission

Branch / tag: [main / v1.0-final] · Commit: [a1b2c3d]
