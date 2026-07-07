# Linear Actuator Serial Control

Arduino firmware that drives a DC linear actuator through an **L298N** (or compatible
H-bridge) motor driver, taking simple single-character commands over the USB serial port.
It's designed to be driven from a host program (e.g. Python) but works from any serial
terminal.

## Commands

The Arduino reads one character at a time from serial at **9600 baud** and replies with a
status string:

| Command | Action  | Response      |
|:-------:|---------|---------------|
| `E`     | Extend  | `EXTENDING`   |
| `R`     | Retract | `RETRACTING`  |
| `S`     | Stop    | `STOPPED`     |

On boot the sketch prints `READY` and leaves the actuator stopped.

## Hardware

- Arduino Uno (or any 5 V AVR board)
- L298N dual H-bridge motor driver module
- 12 V (or actuator-rated) DC linear actuator
- External power supply matching the actuator's voltage/current
- Common ground between the Arduino and the motor supply

## Wiring

The sketch uses these Arduino pins:

| Arduino pin | L298N pin | Purpose                          |
|:-----------:|:---------:|----------------------------------|
| D7          | `ENA`     | Enable / PWM speed (driven HIGH) |
| D6          | `IN1`     | Direction input 1                |
| D4          | `IN2`     | Direction input 2                |
| GND         | `GND`     | Common ground (**required**)     |

### Motor driver → actuator / power

| L298N pin       | Connects to                                             |
|-----------------|---------------------------------------------------------|
| `OUT1` / `OUT2` | The two leads of the linear actuator motor              |
| `+12V` (VS)     | Positive terminal of the external actuator power supply |
| `GND`           | Power-supply ground **and** Arduino GND (shared)        |
| `+5V`           | Leave the onboard 5 V jumper in place if VS ≤ 12 V; otherwise power logic separately |

### Diagram

```
   Arduino                 L298N                Actuator
  +--------+            +-----------+
  |     D7 |----------->| ENA       |
  |     D6 |----------->| IN1   OUT1|----------[ + ]
  |     D4 |----------->| IN2   OUT2|----------[ - ]  Linear Actuator
  |    GND |------+---->| GND       |
  +--------+      |     |  +12V     |<---- +V  ]
                  |     +-----------+          ] External DC supply
                  +--------------------------- GND
```

### Notes

- **Common ground is mandatory** — the Arduino and the motor power supply must share GND
  or the direction signals won't be interpreted correctly.
- `ENA` is held HIGH (`analogWrite(ENA_PIN, 255)`) for full speed. To vary speed, write a
  lower PWM value (0–255) to D7.
- Direction is set by the `IN1`/`IN2` pair:
  - Extend: IN1 = LOW, IN2 = HIGH
  - Retract: IN1 = HIGH, IN2 = LOW
  - Stop: both LOW
- If the actuator moves the opposite way from what you expect, swap the `OUT1`/`OUT2`
  leads (or swap the IN1/IN2 logic in the sketch).
- Do **not** power the actuator from the Arduino 5 V pin — use an external supply sized for
  the actuator's stall current.

## Upload

1. Open `linear_actuator_python.ino` in the Arduino IDE.
2. Select your board and serial port under **Tools**.
3. Click **Upload**.

## Quick test

Open the Serial Monitor at **9600 baud**, set the line ending to *No line ending*, and send
`E`, `R`, or `S`. You should see the matching status line, and the actuator should move.

### Python example

```python
import serial
import time

# Adjust the port: e.g. "COM3" on Windows, "/dev/ttyUSB0" on Linux
actuator = serial.Serial("COM3", 9600, timeout=1)
time.sleep(2)              # wait for the Arduino to reset and print READY
print(actuator.readline().decode().strip())   # -> READY

actuator.write(b"E")       # extend
time.sleep(3)
actuator.write(b"S")       # stop
actuator.close()
```
