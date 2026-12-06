# Hardware

## 3D-printed parts (`3d-models/`)

| File | Purpose |
|---|---|
| `Cube Adaptor.stl` | adaptor between a stepper-motor shaft and a cube face |
| `Nema17 Bracket.stl` | mounting bracket for a NEMA 17 stepper motor |
| `STM32 Case.stl` | case for the STM32F746G-DISCO board |

Licensed under CC BY 4.0 (see `LICENSE.md`). Print settings: _to be added_.

## Electronics

* Controller: STM32F746G-DISCO (STM32F746NGH6, on-board 4.3" touch LCD).
* Six stepper motors, one per cube face, driven with step/direction signals
  generated in software (`firmware/Core/Src/cube_executor.c`).
* Frame: 20x20 V-slot aluminium extrusion.

### Pin map

| Face | Motor | DIR pin | STEP pin |
|---|---|---|---|
| U | 1 | PB15 | PA8 |
| R | 2 | PA15 | PI2 |
| F | 3 | PI3 | PH6 |
| L | 4 | PI0 | PG7 |
| B | 5 | PB4 | PG6 |
| D | 6 | PC6 | PC7 |

Direction signal: DIR low = clockwise (`DIR_CW`), DIR high = counter-clockwise
(`DIR_CCW`) in the firmware's convention.

PF6, PF7, PF8, PF9, PF10 and PA0 are driven low while the robot is moving and
high when idle (`main.c`); these are the driver enable lines, which are active
low on typical stepper drivers.

### Motion timing

| Parameter | Value |
|---|---|
| Steps per 90 degree turn | 400 |
| Step pulse (high and low) | 49 us each, about 10 kHz |
| Pause after each move | 69 ms |
| Time per quarter turn | about 108 ms |
| Time per half turn | about 147 ms |

## Bill of materials

_To be completed: motors, drivers, power supply, wiring._
