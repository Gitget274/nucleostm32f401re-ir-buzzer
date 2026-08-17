# STM32F401RE IR-controlled Music Player

A C firmware project developed in **STM32CubeIDE** for the **NUCLEO-F401RE** development board.

This project implements an interactive IR-controlled audio selector that allows users to pick and play music tracks via a standard home remote control. A numbered list of available tracks is displayed on a PC terminal through UART. Upon pressing a number on the remote, the corresponding track is selected and played.
The infrared signal reception is managed using an internal timer configured in Input Capture mode with Slave Mode Reset on Inout Trigger Source. On each falling edge, the timer automatically resets and triggers an interrupt (ISR), recording the exact time delays between consecutive edges to decode the IR protocol bits and trigger the selected audio playback.
Audio synthesis is managed by two synchronized hardware timers: one handles note duration and delay using interrupts, driving its TRGO signal to control the second timer in Gated Slave Mode, which generates the required PWM tone on the pin connected to the buzzer.

---

## Table of Contents
- [Hardware & Electronic Components](#hardware--electronic-components)
- [How to Run](#how-to-run)
- [License](#license)

---

## Hardware & Electronic Components

Below is the list of electronic hardware and components required to build and test this project:

| Component | Quantity | Description / Notes |
| :--- | :---: | :--- |
| **STM32 Nucleo-F401RE** | 1 | Development board |
| **Piezoelectric Buzzer** | 1 | 38 kHz PS1240P02CT3 |
| **IR Receiver** | 1 | TS0P32338SS1V |
| **IR Remote Controller** | 1 | Standard household TV remote |
| **Passive Components** | As needed | Resistors and capacitors for sensor biasing/filtering (refer to datasheets for exact values) |
| **Breadboard & Wires** | 1 | Standard breadboard and DuPont jumper wires (M-M, M-F) |
| **USB Cable** | 1 | Mini-USB cable for programming, debugging, and serial monitoring |

---

## How to Run

1. Download the source code as a ZIP archive.
2. Extract the contents of the ZIP file into a folder named `nucleostm32f401re-ir-buzzer`.
3. Open **STMicroelectronics STM32CubeIDE**.
4. Go to `File` > `Open Projects from File System...` and select the extracted folder to import and launch the project.

---

## License

This project is licensed under the **MIT License** - see the LICENSE file for details.

### Third-Party & Driver Licenses
The `Drivers/` directory contains libraries provided by STMicroelectronics and ARM:
- **STMicroelectronics HAL Drivers**: Licensed under the **BSD 3-Clause License**.
- **CMSIS & Core Components**: Licensed under the **Apache License, Version 2.0**.

All original copyright, patent, trademark, and attribution notices remain preserved as required by their respective licenses.
