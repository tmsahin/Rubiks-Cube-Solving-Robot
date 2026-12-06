# Third-party code

The MIT licence in `LICENSE` covers the code written for this project:
`simulation/` and, in `firmware/Core/`, `main.c` (application logic),
`cube_executor.c/.h`, `apply_moves.c/.h`, `moves.c/.h`, `print.c/.h`,
`scramble.c/.h` and `solve_*.c/.h`.

The other files in `firmware/` come from STMicroelectronics (STM32CubeMX
generated code and board-support-package files for the STM32F746G-DISCO
board) and keep the licence headers they carry. Please read the header at the
top of each file before reusing it:

| Files | Origin |
|---|---|
| `firmware/Core/Src/stm32746g_discovery*.c`, `firmware/Core/Inc/stm32746g_discovery*.h` | ST board support package (BSP) |
| `firmware/Core/Src/ft5336.c`, `firmware/Core/Inc/ft5336.h` | ST touch-controller driver |
| `firmware/Core/Inc/font*.h`, `fonts.h`, `lcd.h`, `ts.h`, `io.h`, `idd.h`, `audio.h`, `camera.h`, `epd.h`, `gyro.h`, `magneto.h`, `accelero.h`, `tsensor.h`, `rk043fn48h.h` | ST BSP / component headers |
| `firmware/Core/Src/stm32f7xx_*.c`, `system_stm32f7xx.c`, `syscalls.c`, `sysmem.c`, `freertos.c`, `firmware/Core/Startup/*.s`, `firmware/Core/Inc/main.h`, `stm32f7xx_*.h`, `FreeRTOSConfig.h`, linker scripts | STM32CubeMX / STM32CubeIDE generated |

## Not included

The STM32Cube F7 HAL/CMSIS drivers (`Drivers/`) and FreeRTOS (`Middlewares/`)
are **not** copied into this repository. STM32CubeIDE restores them when you
generate code from `firmware/Solver.ioc`; see `firmware/README.md`.
They are distributed by STMicroelectronics and by the FreeRTOS project under
their own licences.

## Hardware files

The 3D models in `hardware/3d-models/` are licensed separately under
CC BY 4.0; see `hardware/LICENSE.md`.
