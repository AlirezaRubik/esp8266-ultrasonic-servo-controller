# Automatic Door / Smart Trash Bin (ESP8266 + Ultrasonic + Servo)

An educational Arduino/ESP8266 project that demonstrates how to build an
**automatic door** or a **smart trash bin lid** using a non-blocking state
machine. When an object comes closer than **7 cm**, the servo rotates through a
two-step sequence and then returns to its initial position, ready for the next
cycle.

This project is intended for teaching purposes: it simulates real-world
scenarios such as:

- **Smart trash bin** — the lid opens automatically when you bring your hand or
  an object close to it.
- **Vehicle access gate** — a simplified simulation of a barrier/gate that opens
  when a car approaches and closes after the vehicle has passed.

---

## Features

- Non-blocking design (no `delay()` in the main loop) — the sensor keeps
  polling while the servo sequence runs.
- Fast ultrasonic polling every **40 ms**.
- Simple and readable **finite state machine (FSM)**.
- Configurable timings via `const` variables.
- Serial output for debugging and monitoring.

---

## Hardware Requirements

| Component                     | Quantity |
| ----------------------------- | -------- |
| NodeMCU ESP8266 (or Arduino)  | 1        |
| HC-SR04 Ultrasonic Sensor     | 1        |
| SG90 / MG996R Servo Motor     | 1        |
| Jumper wires                  | —        |
| External 5V power supply      | 1 (recommended for the servo) |

---

## Wiring / Pin Mapping

| Signal        | NodeMCU Pin | GPIO |
| ------------- | ----------- | ---- |
| HC-SR04 TRIG  | D1          | 5    |
| HC-SR04 ECHO  | D2          | 4    |
| Servo Signal  | D5          | 14   |

> **Note:** Power the servo from a separate 5V supply and connect the grounds
> together. Powering a servo directly from the NodeMCU 3.3V pin can cause
> resets and unstable behavior.

---

## How It Works

The system is driven by a state machine with three states:

| State           | Servo Angle | Behavior                                              |
| --------------- | ----------- | ----------------------------------------------------- |
| `IDLE`          | 0°          | Waiting for an object closer than 7 cm                 |
| `STEP_ONE_LEFT` | 90°         | Holds for **7 seconds**                                |
| `STEP_TWO_LEFT` | 180°        | Holds for **2 seconds**, then resets to 0° and `IDLE`  |

### Sequence

1. In `IDLE`, the ultrasonic sensor is read every 40 ms.
2. If the measured distance is **less than 7 cm**, the servo moves to **90°**
   and the state changes to `STEP_ONE_LEFT`.
3. After **7 seconds**, the servo moves to **180°** (`STEP_TWO_LEFT`).
4. After **2 seconds** at 180°, the servo returns to **0°** and the system goes
   back to `IDLE`, ready for the next cycle.

---

## Configuration

All timings and thresholds are defined as constants at the top of the sketch:
```cpp
const unsigned long SENSOR_INTERVAL   = 40;    // Sensor polling interval (ms)
const unsigned long WAIT_TIME_MS      = 7000;  // Hold time at 90 degrees (ms)
const unsigned long HOLD_OPEN_TIME_MS = 2000;  // Hold time at 180 degrees (ms)
if (currentState == IDLE && distance > 0.0 && distance < 7.0) { ... }
//Change 7.0 to adjust the detection range (in centimeters).

return (duration * 0.0343) / 2.0;
// 0.0343 cm/µs is the speed of sound at ~20 °C.
// The result is divided by 2 because the sound travels to the object and back.
// A timeout of 25 ms (~4 m) is used in pulseIn(); if no echo is received,the function returns 999.0 as an “out of range” value.