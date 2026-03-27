# Industrial Press Safety System – ESP32 (ESP-IDF)

## Overview

This project implements a simplified industrial press safety system using the ESP32. It is designed to simulate real-world safety constraints commonly found in industrial automation, such as interlocks, sequential input validation, and fault handling.

The system was developed using the ESP-IDF framework and structured following modular and scalable firmware design principles.

## Demo

<p align="center">
  <img src="./demo.gif" alt="System Demo" width="600">
</p>


## Features

* Finite State Machine (FSM) for deterministic control
* Interrupt-driven button handling with debounce
* Non-blocking actuator control using `esp_timer`
* Safety validation using simulated sensors
* Error state with manual reset requirement
* Modular driver architecture
* Clean application layer separation


## System Description

The system simulates a press machine that can only be activated when all safety conditions are met.

### Safety Conditions

The actuator is triggered only if:

1. The door is closed (sensor 1 active)
2. The workpiece is correctly positioned (sensor 2 active)
3. Two buttons are pressed in the correct sequence within a defined time window


## Hardware Mapping

### Inputs

| Component | Description                       | GPIO   |
| --------- | --------------------------------- | ------ |
| BTN1      | First activation button           | GPIO18 |
| BTN2      | Second activation button          | GPIO19 |
| RESET     | System reset button               | GPIO23 |
| SW1       | Door closed sensor (DIP switch)   | GPIO22 |
| SW2       | Piece present sensor (DIP switch) | GPIO21 |

### Outputs

| Component   | Description                 | GPIO  |
| ----------- | --------------------------- | ----- |
| LED (Green) | Actuator (press simulation) | GPIO2 |
| LED (Red)   | Error indication            | GPIO4 |


## State Machine

The system is controlled by a finite state machine with the following states:

### `STATE_IDLE`

* Waits for BTN1
* If BTN2 is pressed first → enters error state

### `STATE_WAIT_BTN2`

* Waits for BTN2 within a defined time window (`LATCH_TIMER`)
* If timeout occurs → error
* If sensors are invalid → error
* If valid → transitions to `STATE_ACTUATING`

### `STATE_ACTUATING`

* Activates the actuator for a fixed duration
* Returns to `STATE_IDLE` after completion

### `STATE_ERROR`

* Activates error indicator (red LED)
* Ignores BTN1 and BTN2
* Requires RESET button to return to `STATE_IDLE`


## Project Structure

```
├── lib/
│   ├── button/
│   ├── sensor/
│   ├── actuador/
│   ├── fsm/
│   └── app/
├── src/
│   └── main.c
├── wokwi.toml
├── diagram.json
└── platformio.ini
```


## Software Architecture

The project follows a layered architecture:

* **Drivers Layer**: GPIO, sensors, actuator, buttons
* **Control Layer**: FSM (finite state machine)
* **Application Layer**: System initialization and main loop (`app.c`)
* **Entry Point**: `main.c`


## Key Design Decisions

* **Non-blocking design**: No delays used in control logic
* **Interrupt-based inputs**: Buttons use GPIO interrupts
* **Timer-based actuator**: Uses `esp_timer` for precise timing
* **Fail-safe behavior**: Any invalid condition leads to a safe error state
* **Manual recovery**: Reset is required after error (industrial standard)


## Simulation

The system is designed to run on:

* ESP32 DevKitC
* PlatformIO
* Wokwi simulator


You can explore the hardware setup and interact with the system online via Wokwi. Please, upload the firmware.elf on in:

[View Project Simulation](https://wokwi.com/projects/459496917584651265)

### DIP Switch Usage

The DIP switch simulates digital sensors:

* ON → logical HIGH (active)
* OFF → logical LOW (inactive)


## How to Run

1. Clone the repository
2. Open the project in PlatformIO
3. Build and upload to ESP32 or run in Wokwi
4. Use buttons and switches to interact with the system


## Future Improvements

* Runtime configuration via UART
* Logging system using `ESP_LOG`
* Event-driven architecture with queues
* Multi-tasking with FreeRTOS
* Watchdog integration
* Hardware abstraction layer (HAL)


## Auhtor

Jordan Willian Marques Pereira

Contact: jordan.willian.mp@gmail.com
