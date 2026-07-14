# Smart Bridge

An Arduino-based proof of concept for a bridge deck that automatically raises when floodwater rises past a set level, keeping the crossing usable instead of submerged.

## Problem

In many flood-prone regions, a single low bridge is the only route across a river or channel. When water levels rise, that bridge goes under and the crossing is cut off, often for hours or days, exactly when people most need to move. This project explores a simple automatic response: detect rising water and lift the deck above it.

## How it works

A water-level sensor watches the level near the bridge. When the reading crosses a threshold, an Arduino Uno drives two servos that raise the deck and triggers an audible alarm. When the water recedes below the threshold, the deck lowers back to its resting position.

This is a scaled desktop model, not a load-bearing design. The servos and linkage stand in for whatever actuation a real structure would use.

## Hardware

- Arduino Uno
- Resistive soil-moisture module (FC-28 style) used here as a low-cost water-contact / level sensor
- 2x hobby servos (deck lift mechanism)
- Buzzer (alarm, optional)
- Breadboard, jumper wires

## Wiring

| Component        | Arduino pin |
|------------------|-------------|
| Sensor AO        | A1          |
| Sensor VCC       | 5V          |
| Sensor GND       | GND         |
| Servo 1 signal   | D6          |
| Servo 2 signal   | D7          |
| Buzzer           | D3          |

Servo power and ground run to the Uno's 5V / GND rails in the demo. See Limitations below.

## Behaviour

At startup the deck sits in its lowered position (servo 1 at 0 deg, servo 2 at 90 deg). Each loop the sketch reads the sensor, scales it to a 0–100 value, and compares it to a threshold of 50:

- **Above threshold (flood):** buzzer on, servos swing to the raised position.
- **Below threshold (normal):** buzzer off, servos return to the lowered position.

## Calibration

The trigger point lives in one line:

```cpp
if (sm > 50)
```

Before relying on it, open the Serial Monitor and watch the raw values as you wet and dry the sensor. Set the threshold based on what you actually see. Note that on many of these modules the reading drops as the sensor gets wetter, in which case the comparison should be `<` rather than `>`.

## Limitations and honest notes

- This is a demonstration model. It is not calibrated to a real water level, carries no load, and is not weatherproof.
- The moisture sensor is a rough contact/level proxy, not a proper water-level sensor. A production version would use an ultrasonic or pressure-based level sensor with a sealed enclosure.
- There is no hysteresis yet, so water sitting near the threshold makes the deck oscillate. A deadband (raise above one level, lower below a lower one) plus debouncing would fix this.
- Both servos are powered from the Uno's regulator in the demo wiring. Under stall this can brown out the board. A real build should use a separate servo supply sharing a common ground.
- There is no manual override or fail-safe state, which any safety-critical version would need.

## Possible improvements

- Ultrasonic level sensing instead of contact sensing
- Hysteresis and debounce on the trigger
- Independent servo power supply
- Status LEDs / logging
- Manual override and a defined safe state on sensor fault

## Files

- `code.ino` — the Arduino sketch
- `Smart Bridge Pictorial.jpg` — Fritzing breadboard diagram