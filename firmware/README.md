# Firmware (STM32F746G-DISCO)

STM32CubeIDE project `Solver`. FreeRTOS runs the touch UI; two on-screen
buttons start the robot:

| Button | Touch area (x, y) | Action |
|---|---|---|
| Scramble | 50-200, 80-180 | `scramble_cube(cube, 30)`: 30 random moves, each one also turned by the motors |
| Solve | 280-430, 80-180 | runs the 7 solver steps; every move updates the cube model and drives the motors |

## Project layout

| Path | Contents |
|---|---|
| `Core/Src/main.c` | UI, touch handling, task setup, scramble/solve flow |
| `Core/Src/cube_executor.c` | step/direction pulses for the 6 stepper motors (pin map and timing at the top of the file) |
| `Core/Src/apply_moves.c`, `moves.c`, `scramble.c`, `solve_*.c` | cube model and layer-by-layer solver (same algorithm as `../simulation`, plus the motor hook) |
| `Solver.ioc` | CubeMX configuration (clock tree, pins, FreeRTOS) |

## Building

The HAL/CMSIS drivers and FreeRTOS are not stored in this repository (see
`../THIRD_PARTY.md`). To build:

1. Install STM32CubeIDE and the firmware package **STM32Cube FW_F7 V1.17.4**
   (the version recorded in the `.ioc`).
2. Create a new STM32CubeIDE workspace and import this folder
   (*File > Import > Existing Projects into Workspace*).
3. Open `Solver.ioc` and press *Generate Code*; this restores `Drivers/`
   and `Middlewares/`.
4. Build and flash with an ST-LINK (the board has one on-board).

> Status: the simulation in `../simulation` has automated tests (run them with
> `ctest`; there is no CI). The firmware has not been compiled from this
> repository layout, so step 3 may need small adjustments on your machine.
> Please open an issue if it does.

## Before you run it

* The cube must be **solved** when the firmware starts. The software model
  always starts solved and there is no sensing (see the main README).
* To check wiring and rotation directions, call `run_motor_test_sequence()`
  (in `cube_executor.c`) once from `main.c`; it turns each motor 90 degrees
  clockwise and back. It is not called by default.
* The status line shows the solve time and move count after a solve
  (`SOLVED: <s> (<n> moves)`); a half turn such as `U2` counts as one move.
