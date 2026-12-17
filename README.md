# STM32 OLED Potentiometer Drawer

A simple Etch-a-Sketch style drawing toy built with an **STM32 Black Pill (STM32F4)**, a **0.96" I2C OLED display**, two **10k potentiometers**, and two **push buttons**. Written in C using the **STM32 HAL** library, with a custom-written OLED driver and a companion KiCad PCB design.

## Features
- **X/Y Drawing:** Two 10k potentiometers control the cursor position via **ADC1** (12-bit, discontinuous scan mode on `PA0` and `PA1`).
- **Pen Toggle:** One push button toggles drawing on/off (lets you move the cursor without leaving a trail).
- **Clear Screen:** Second push button wipes the display via an external interrupt (`EXTI`).
- **Custom OLED Driver (`oled.c`):** Written from scratch over **HAL I2C** (`I2C1`) instead of using an external library:
  - Framebuffer management (`oled_clear`, `oled_update`, `oled_set_pixel`, `oled_clear_pixel`, `oled_check_state`)
  - Initialization and power control (`oled_init`, `oled_on`, `oled_off`)
  - Line drawing using Bresenham's algorithm (`oled_draw_line`) so fast knob movements don't leave gaps
  - Bonus wave animation function (`oled_wave`)

## Hardware & PCB
- **MCU:** STM32 Black Pill (socketed via 2× `1x20` female pin headers)
- **Display:** 4-pin I2C OLED (`GND`, `3.3V`, `SCL`, `SDA`)
- **Input:** 2× 10k horizontal trimmer potentiometers (`RM-065`), 2× 6×6 mm tactile push buttons with 10k pull-down resistors
- **PCB:** 2-layer custom board designed in KiCad (`56 × 38.5 mm`), ERC/DRC clean with Gerber/drill files ready for fabrication.
<img width="1082" height="676" alt="image" src="https://github.com/user-attachments/assets/33adc862-a19d-481e-952d-38fed6bb441e" />
<img width="2048" height="1536" alt="image" src="https://github.com/user-attachments/assets/6208e7e6-58c8-4723-8a03-4489885d8f4f" />

