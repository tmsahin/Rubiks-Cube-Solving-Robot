# Rubik's Cube Solving Robot

A robot that scrambles a 3x3 Rubik's cube and solves it again, using six
stepper motors (one per face) and a layer-by-layer ("beginner's method")
solver that I wrote in C. It runs on an STM32F746G-DISCO board with a touch
screen: one button scrambles the cube, the other solves it. With an external
Kociemba solver on a PC, the same hardware solved a cube in 2.48 seconds (see
[Results](#results)).

> **Status: testing phase.** The solver is tested in simulation. The robot is
> open-loop (no sensors), which has consequences described under
> [Limitations](#limitations).

<p align="center">
  <img src="docs/images/robot-overview.jpg" alt="The robot: an aluminium frame with six stepper motors, each holding one face of a Rubik's cube" width="720">
</p>

The robot as built: an aluminium extrusion frame with 3D-printed motor
brackets. Six stepper motors, one per face, are coupled to the cube through
flexible shaft couplings.

## How it works

1. The firmware keeps a software model of the cube (`char cube[6][3][3]`,
   faces U, R, F, L, B, D with centres W, R, G, O, B, Y).
2. The model **starts in the solved state** when the board boots. The physical
   cube must be solved at that moment too.
3. **Scramble** applies 30 random moves. Every move updates the model and turns
   the corresponding motor, so the model and the real cube stay in step.
4. **Solve** runs the solver on the model. It works in 7 steps: white cross,
   white corners, second layer, yellow cross, yellow edges, yellow corner
   positions, yellow corner orientations. Each move it chooses is applied to
   the model and executed by the motors.
5. When finished, the screen shows the solve time and the number of moves.

There is no camera or colour sensor: the robot never looks at the cube. It
trusts that the model matches reality.

## Electronics

<table>
  <tr>
    <td width="40%" align="center">
      <img src="docs/images/driver-board.jpg" alt="Soldered driver board with six heat-sinked stepper driver modules">
    </td>
    <td width="60%" align="center">
      <img src="docs/images/prototype-wiring.jpg" alt="Jumper-wire prototype wiring between the driver board and the STM32 board">
    </td>
  </tr>
  <tr>
    <td align="center"><sub>Soldered driver board: six heat-sinked stepper driver modules with capacitors and header pins.</sub></td>
    <td align="center"><sub>Prototype wiring between the driver board and the STM32 board, done with jumper wires.</sub></td>
  </tr>
</table>

## Repository layout

| Folder | Contents |
|---|---|
| [`simulation/`](simulation) | The cube model and solver as a plain C program for a PC, with automated tests |
| [`firmware/`](firmware) | STM32CubeIDE project for the robot (touch UI, motor control, same solver) |
| [`hardware/`](hardware) | 3D-printable parts, pin map, motion timing |

## Try the simulation

Needs a C compiler and CMake.

```
cmake -S simulation -B build
cmake --build build
./build/rubiks_sim          # scrambles a virtual cube and solves it step by step
ctest --test-dir build --output-on-failure
```

(On Windows with Visual Studio the executables are in `build/Debug/`.)

## Results

From the automated tests in `simulation/tests/test_solver.c`:

| Check | Result |
|---|---|
| 5000 pseudo-random scrambles of 5-50 moves (fixed seed) | **5000 / 5000 solved** |
| Moves per solve (a half turn such as `U2` counts as 1) | average 131.5, maximum 192 |
| Move identities (`X X' = identity`, `(R U R' U')` has order 6, ...) | pass |
| `scramble_cube` then `undo_scramble` restores a solved cube | pass |
| Memory/undefined-behaviour check (AddressSanitizer, UBSan) | clean |

The solver averages about 110 quarter turns and 22 half turns per solve. With
the step timing in `cube_executor.c` (49 us for each half of a step pulse, 69 ms
pause per move), that is **about 15 seconds of motor time per solve on average**
(15.1 s calculated; up to about 22 s for the longest solves). These times are
calculated from the constants, not measured on the robot yet. They are for the
solver in this repository only.

### Fast mode with an external Kociemba solver

The same robot solved a cube in **2.48 seconds** when a PC computed the
solution with Kociemba's two-phase algorithm and sent it to the STM32 over UART
for execution. This time was measured by the author; a video is still to be
added. The PC-side program and the UART receiver code are **not part of this
repository**, and the Kociemba implementation is not my work. The 131.5 moves
and the 15 seconds above are for the solver in this repository, which runs
entirely on the STM32.

## Limitations

* **Open loop.** If a motor skips steps, a cube face slips, or the cube is not
  solved when the board boots, the model no longer matches the real cube and the
  solve will fail. There is no way for the robot to detect this.
* **The cube must be solved at power-up.** The model is not stored and always
  starts solved; to scramble by hand you would need a way to enter the state.
* **Long solutions.** The beginner's method averages about 130 moves; an
  optimal solution is at most 20 moves (half-turn metric). This was a
  deliberate choice to write the solver myself rather than use an existing
  one.
* **Blocking motor control.** Step pulses are generated with busy-wait delays
  in software, so the CPU does nothing else while a move runs.
* **No automated build.** There is no CI. I run the simulation tests by hand
  (`ctest`), and the firmware has not been compiled from this repository
  layout.

## Future work

* Colour sensing (camera) to read the real cube state and to detect slips.
* Optimised solving (fewer moves) and timer-driven step generation.
* Measured solve times for the built-in solver, and a video of the robot
  solving a cube.
* Publishing the PC-side Kociemba setup and the UART receiver.

## Licence

* Code (`simulation/`, and my files in `firmware/Core/`): [MIT](LICENSE).
* 3D models and hardware documents: [CC BY 4.0](hardware/LICENSE.md).
* STMicroelectronics-generated files keep their own licences; see
  [THIRD_PARTY.md](THIRD_PARTY.md).
