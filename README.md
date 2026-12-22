# FanGuard – Smart Enclosure Cooling Controller with Fan-Failure Detection

EEE 461 Embedded System Design project – Sinan Hızlı, Teoman Özgören (İzmir University of Economics, 2026)

FanGuard measures the enclosure temperature with an LM35, drives a 4-pin PWM fan along a
temperature curve, measures the real fan speed from the tachometer and raises FAN FAIL,
OVER-TEMP and SENSOR FAULT alarms with a buzzer. Status is shown on an SSD1306 OLED and
logged to a PC as CSV.

## Hardware

| Function | Part | MCU pin (NUCLEO-F411RE) |
|---|---|---|
| Temperature | LM35DZ, 1 kΩ series + 100 nF to GND, 10 kΩ pull-down at sensor output | PA0 (A0), ADC1_IN0 |
| Fan PWM | ARCTIC P8 PWM PST, pin 4 | PB4 (D5), TIM3_CH1, open-drain, 25 kHz |
| Fan tach | fan pin 3, 10 kΩ pull-up to 3.3 V | PA8 (D7), TIM1_CH1 input capture |
| OLED | SSD1306 128×64, I2C 0x3C, 3.3 V | PB8 (D15) SCL, PB9 (D14) SDA |
| Buzzer | active buzzer module (low-level trigger), 3.3 V | PA9 (D8) |
| Button / LED | on-board B1 / LD2 | PC13 / PA5 |
| Test pin | oscilloscope timing pulses | PC8 |
| PC link | ST-LINK virtual COM port, 115200 8N1 | PA2 / PA3 (USART2) |

Fan supply: 12 V from NI ELVIS through a 1N5819 diode (cathode stripe towards the fan).
All grounds (Nucleo GND, ELVIS GND, fan pin 1) are tied together.

## Firmware

STM32CubeMX + STM32CubeIDE 2.x, STM32 HAL, FreeRTOS (CMSIS-RTOS v2).

| Task | Period | Priority | Work |
|---|---|---|---|
| ControlTask | 100 ms | AboveNormal | temperature (64-sample mean), fan curve, RPM, alarms, buzzer, B1, IWDG refresh |
| DisplayTask | 250 ms | Normal | OLED (4 Hz) |
| LogTask | 1000 ms | BelowNormal | CSV line (1 Hz), LD2 heartbeat |

CubeMX settings: SYSCLK 84 MHz (HSI + PLL), HAL time base TIM11, TIM2 TRGO 400 Hz
(PSC 8399, ARR 24) → ADC1 IN0 (480 cycles) → DMA2 Stream0 circular, TIM3 PWM
(PSC 0, ARR 3359), TIM1 input capture (PSC 839, falling edge, filter 15),
I2C1 400 kHz, USART2 115200, IWDG (prescaler 32, reload 499 ≈ 500 ms),
FreeRTOS CMSIS_V2 with USE_NEWLIB_REENTRANT enabled, defaultTask stack 512 words.

Files written by the group (inside the CubeMX `USER CODE` blocks):

- `Core/Src/main.c` – tasks, fan curve, RPM, alarms, logging
- `Core/Src/ssd1306.c`, `Core/Inc/ssd1306.h` – small SSD1306 driver with a 5×7 font
- `tools/fanguard_log.py` – PC logger and plotter (pyserial + matplotlib)

Test builds: set `TIMING_TEST` (PC8 pulses for T-1 / T-5 / execution time) and
`HANG_TASK` (task blocked by the 3-second B1 hold, for T-10) at the top of `main.c`.

## Using it

1. Open the project in STM32CubeIDE, build, Run.
2. Connect a serial terminal (115200 8N1) or run
   `python tools/fanguard_log.py record COM5 --minutes 10`.
3. Short B1 press mutes an active alarm; holding B1 for 3 s blocks a task to test the watchdog.

## Licences

STM32CubeF4 HAL and generated code: BSD-3-Clause (STMicroelectronics).
CMSIS: Apache-2.0. FreeRTOS kernel: MIT. Group code: MIT.
