# Line-Following Robot — Arduino Uno

Firmware for a Firebird differential-drive robot that autonomously follows a black line on a white surface using three IR sensors.
## Hardware
- Arduino Uno (ATmega328P)
- Firebird robot chassis with 3 front-mounted IR sensors (left/middle/right)
- Motor driver on PD7/PB0/PD5 (left motor) and PB5/PB4/PD6 (right motor)

## Files
- `LINE_FOLLOWER_MERGED.ino` — main sketch and control logic
- `adc.h` / `adc.cpp` — ADC init and sensor reads
- `motor.h` / `motor.cpp` — motor pin config, Timer0 PWM, drive functions, and `rotate()` for pivot turns
- `serial.h` / `serial.cpp` — USART init/read/write at 9600 baud (for debugging)

## Control logic
- **Centered on line** → drive straight
- **Drifted left/right** → slow the corresponding wheel to correct
- **T-section** (left + middle on line, right sensor off) → pivot in place via `rotate()`
- **Line lost** (all sensors off) → stop

Cleaned up from the source labs: removed a dead/duplicate sensor-pattern branch, and replaced a fixed-delay forward-turn at T-sections with a proper pivot turn.

## Tuning
- `th` in the `.ino` — IR threshold for line vs. background; adjust to your track's contrast and lighting.
- `rotate()`'s 1000 ms delay in `motor.cpp` — tune against your motor speed/PWM duty cycle for a ~90° pivot.

## Build
Open `LINE_FOLLOWER_MERGED.ino` in the Arduino IDE (or `arduino-cli`) with the folder name unchanged — Arduino requires the sketch folder name to match the main `.ino` file.
