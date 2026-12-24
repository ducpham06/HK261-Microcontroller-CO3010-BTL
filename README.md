# CO3009 BTL – Two-road traffic light on XNUCLEO-F103RB
 
Class: TN01 · Members: Phạm Minh Đức – 2414106, Trần Nguyễn Việt Hưng – 2411384
 
Traffic light for a two-road intersection on the XNUCLEO-F103RB (STM32F103RB), with automatic,
manual and tuning modes and DHT20 temperature/humidity on an I2C LCD, all running on an O(1)
cooperative scheduler.
 
## Features
 
| Mode | What it does | LCD |
|---|---|---|
| Automatic | Both roads cycle red, green, amber with a countdown | `AUTO 1:R05 2:G03` |
| Manual | Button 2 steps to the next light state; returns to automatic after 10 s without a press | `MANUAL  1:R  2:G` |
| Tuning | Edits the red, amber and green durations (1–99 s); both roads stay red | `TUNE RED    07s` / `Saved: 05s` |
| Temperature, humidity | DHT20 measured every 2 s, shown in automatic and manual modes | `T: 31.7C H:61.5%` |
 
After power-on or reset the system starts in automatic mode with road 1 red and road 2 green.
Default durations: red 5 s, amber 2 s, green 3 s. Edited durations are kept in RAM, so a reset
restores the defaults.
 
## Operation
 
| Button | Automatic | Manual | Tuning |
|---|---|---|---|
| Button 1 (D7) | Go to manual | Go to tuning | Next color (red → amber → green), then back to automatic |
| Button 2 (D8) | – | Next light state | Increase (hold to repeat) |
| Button 3 (D9) | – | – | Save |
| Button 4 (D10) | – | – | Decrease (hold to repeat) |
 
- Holding Button 2 or 4 for 1 s repeats the change every 500 ms.
- A value is only kept after Button 3; moving on with Button 1 drops an unsaved value.
- **Red = amber + green** always holds. Saving red or amber recalculates green, and saving green
  recalculates red. An invalid value is refused and the LCD goes back to the saved one.
 
Demo video: https://drive.google.com/file/d/1_0O_psPJh23anwXwNL1Cnu04a84bSEAu/view
 
## Hardware
 
| Device | Arduino pin | STM32 pin | Mode | User Label |
|---|---|---|---|---|
| Traffic light 1 | D3, D4 | PB3, PB5 | Output push-pull | TL1_A, TL1_B |
| Traffic light 2 | D5, D6 | PB4, PB10 | Output push-pull | TL2_A, TL2_B |
| Buttons 1, 2 | D7, D8 | PA8, PA9 | Input, pull-up | BTN_1, BTN_2 |
| Buttons 3, 4 | D9, D10 | PC7, PB6 | Input, pull-up | BTN_3, BTN_4 |
| DHT20, LCD 16×2 (PCF8574) | I2C slot | PB8 (SCL), PB9 (SDA) | I2C1, 100 kHz | – |
| On-board LEDs (unused) | – | PA5, PC9 | Output push-pull | LD2, LED_2 |
| USER button (unused) | – | PC13 | Input | BTN_USER |
 
I2C addresses (7-bit): DHT20 `0x38`, LCD `0x21`. If the LCD stays blank on another module, change
`LCD_ADDR` in `lcd.c` (`0x27` and `0x3F` are also common).
 
Signals for each light module (`CODE_*` in `traffic_light.c`):
 
| A | B | Light |
|---|---|---|
| 0 | 0 | Off |
| 0 | 1 | Amber |
| 1 | 0 | Green |
| 1 | 1 | Red |
 
## Build and flash
 
1. `git clone https://github.com/ducpham06/HK261-Microcontroller-CO3010-BTL.git`
2. STM32CubeIDE → File → Open Projects from File System → select the `STM32` folder.
3. Build (Ctrl + B).
4. Connect the board by USB and press Run to flash it.
 
If you change `STM32.ioc`, keep **SYS → Debug = Serial Wire** (it also frees PB3 and PB4 for the
lights) and the **TIM2 global interrupt** enabled.
 
## Folder structure
 
```
├── STM32/
│   ├── Core/
│   │   ├── Inc/     one header per module
│   │   └── Src/     global.c  scheduler.c  software_timer.c  button.c  traffic_light.c
│   │                dht20.c  lcd.c  fsm_automatic.c  fsm_manual.c  fsm_tuning.c
│   │                main.c and the other CubeMX files
│   ├── Drivers/     HAL, CMSIS
│   └── STM32.ioc
└── README.md
```
 
| Layer | Files | Rule |
|---|---|---|
| Application | `fsm_automatic`, `fsm_manual`, `fsm_tuning`, `global` | No HAL calls |
| Scheduler | `scheduler` | `SCH_Update` is O(1); one-shot tasks supported |
| Modules | `software_timer`, `button`, `traffic_light`, `dht20`, `lcd` | With `main.c`, the only place that calls HAL |
 
## Tasks
 
One tick is 10 ms: TIM2 at 64 MHz with PSC = 6399 and ARR = 99. The TIM2 interrupt calls
`SCH_Update`, and the main loop calls `SCH_Dispatch_Tasks`.
 
| Task | Delay (ticks) | Period (ticks) | Job |
|---|---|---|---|
| `timer_run` | 0 | 1 | Software timers |
| `button_read` | 0 | 1 | Debounce buttons, detect press and hold |
| `fsm_automatic_run` | 0 | 1 | Automatic mode |
| `fsm_manual_run` | 0 | 1 | Manual mode |
| `fsm_tuning_run` | 0 | 1 | Tuning mode |
| `dht20_trigger` | 0 | 200 (2 s) | Start a measurement |
| `dht20_read` | 8 (80 ms) | 0 (one-shot) | Read the result; added by `dht20_trigger` |
| `lcd_refresh` | 0 | 25 (250 ms) | Redraw the LCD lines that changed |
 
## Submission
 
Branch: `main` · Tag: `v1.0-final`
 
