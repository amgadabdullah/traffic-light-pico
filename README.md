# Smart Traffic Light System | Raspberry Pi Pico

A three-junction traffic light controller that coordinates nine LEDs using fixed timing and a flashing green warning. Built as an Embedded Systems coursework project at UniSIRAJ (BOT 4043).

[**Run the original Wokwi simulation**](https://wokwi.com/projects/449393041295760385) · [Arduino sketch](sketch.ino) · [Circuit diagram](diagram.json)

## What it demonstrates

- GPIO control on the Raspberry Pi Pico (RP2040) using Arduino C/C++.
- Coordination of three traffic signals, allowing one junction to proceed at a time.
- Reusable green-phase logic with a timed blinking warning before yellow.
- Hardware prototyping and virtual circuit simulation with Wokwi.

## Signal sequence

| Phase | Duration | Active junction | Other two junctions |
| --- | ---: | --- | --- |
| Steady green | 5 s | 🟢 Green | 🔴 Red |
| Flashing green | 1.5 s | 🟢 On/off every 250 ms | 🔴 Red |
| Yellow | 3 s | 🟡 Yellow | 🔴 Red |
| Handover | Next phase | 🔴 Red | Next junction starts green |

The sequence repeats for junctions 1 → 2 → 3 → 1. Each junction has a nominal 9.5-second active phase (including yellow); the complete cycle takes approximately 28.5 seconds, excluding instruction overhead. The flashing phase has three complete 500 ms on/off cycles. Each junction stays red during the other two junctions' active phases (about 19 seconds).

## GPIO mapping

The Wokwi circuit uses Raspberry Pi Pico GPIO numbers, not physical header pin positions.

| Junction | Red | Yellow | Green |
| --- | --- | --- | --- |
| 1 | GP1 | GP2 | GP3 |
| 2 | GP10 | GP11 | GP12 |
| 3 | GP21 | GP20 | GP19 |

## Components

- Raspberry Pi Pico (RP2040)
- 9 LEDs (3 red, 3 yellow, 3 green)
- For a physical prototype, 9 current-limiting resistors (the report suggests 220 Ω), breadboard, jumper wires and USB cable.

## Getting started

1. Open the [Wokwi simulation](https://wokwi.com/projects/449393041295760385) and start it.
2. Observe junction 1, then junction 2, then junction 3. During each steady or blinking green and yellow phase, the other two junctions should show red.
3. To review or modify the timing, open [sketch.ino](sketch.ino). Change the four timing constants as needed for the experiment.
4. For local Arduino IDE use, put sketch.ino in a folder named sketch and select an appropriate Raspberry Pi Pico board from installed RP2040 board support. Follow the GPIO table and use a series resistor for every LED when wiring real hardware.

## Validation

The original coursework report describes Wokwi testing of phase sequencing, blinking timing and coordination. The following are reproducible checks derived from the archived program. They have not been independently rerun on physical hardware for this repository update.

| Check | Expected observation |
| --- | --- |
| Start and progression | J1 → J2 → J3, then repeat |
| Steady green | 5 seconds per junction |
| Green warning | Three on/off cycles at 250 ms per state |
| Yellow | 3 seconds before red |
| Coordination | Other two junctions remain red during each active phase |

## Limitations and next steps

The original fixed-time sketch and Wokwi circuit are preserved here. The program uses blocking delay calls, so future sensor input or pedestrian requests would need a non-blocking millis()-based state machine. The sketch has no explicit all-red startup or inter-junction clearance interval. The simulator diagram also connects GP1 to its serial monitor and shows LEDs without individual resistors; resolve the GP1 conflict and add current-limiting resistors before building a physical circuit.

Possible extensions include pedestrian crossing requests, vehicle detection and adaptive timing, logging and remote IoT monitoring. This is an educational demonstration for a model intersection, not a road traffic controller.

## Project files

| File | Purpose |
| --- | --- |
| [sketch.ino](sketch.ino) | Original Arduino program recovered from the Wokwi export |
| [diagram.json](diagram.json) | Original Wokwi circuit configuration |
| README.md | Project documentation and verification guide |

**Author:** Amgad Abdullah · Information Technology (IoT) student, Malaysia
