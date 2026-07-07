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
- Low-voltage DC linear actuator (powered from the Arduino — no external supply needed)

> This actuator draws little enough current to run directly off the Arduino's 5 V rail
> through the motor driver, so no separate power supply is required. If you later swap in a
> higher-voltage or higher-current actuator, add an external supply to the driver's `VS`
> input instead.

## Wiring

The sketch uses these Arduino pins:

| Arduino pin | L298N pin | Purpose                          |
|:-----------:|:---------:|----------------------------------|
| D7          | `ENA`     | Enable / PWM speed (driven HIGH) |
| D6          | `IN1`     | Direction input 1                |
| D4          | `IN2`     | Direction input 2                |
| GND         | `GND`     | Common ground (**required**)     |

### Motor driver → actuator / power

| L298N pin       | Connects to                                                    |
|-----------------|----------------------------------------------------------------|
| `OUT1` / `OUT2` | The two leads of the linear actuator motor                     |
| `+12V` (VS)     | Arduino `5V` pin (powers the actuator through the driver)      |
| `GND`           | Arduino `GND`                                                  |
| `+5V`           | Leave the onboard 5 V jumper in place (logic drawn from VS)    |

### Diagram

```
   Arduino                 L298N                Actuator
  +--------+            +-----------+
  |     D7 |----------->| ENA       |
  |     D6 |----------->| IN1   OUT1|----------[ + ]
  |     D4 |----------->| IN2   OUT2|----------[ - ]  Linear Actuator
  |     5V |----------->| +12V (VS) |
  |    GND |----------->| GND       |
  +--------+            +-----------+
```

### Notes

- Power comes from the Arduino's `5V` pin into the driver's `VS` input — no external supply.
- The L298N drops roughly 2 V, so the actuator sees ~3 V from the 5 V rail. If it's sluggish
  or stalls, that voltage drop is the likely cause and a small external supply would help.
- `ENA` is held HIGH (`analogWrite(ENA_PIN, 255)`) for full speed. To vary speed, write a
  lower PWM value (0–255) to D7.
- Direction is set by the `IN1`/`IN2` pair:
  - Extend: IN1 = LOW, IN2 = HIGH
  - Retract: IN1 = HIGH, IN2 = LOW
  - Stop: both LOW
- If the actuator moves the opposite way from what you expect, swap the `OUT1`/`OUT2`
  leads (or swap the IN1/IN2 logic in the sketch).
- Keep an eye on the Arduino's regulator — if the actuator gets warm/draws more than the
  board's 5 V rail can supply, move it to an external supply on `VS`.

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
