# Stage 2 – Audio and RTOS integration (increment 1)

This increment adds a portable PCM16 audio device contract (`include/ev_audio.h`)
and a small lifecycle manager (`src/ev_audio.c`). It supports one input and one
output device. It also adds optional FreeRTOS queue, mutex, task, delay and tick
wrappers under `platform/freertos/`.

## Contract
- PCM signed 16-bit little-endian, mono or stereo.
- Sample rate and frames per buffer are explicit.
- Driver read/write reports actual bytes transferred.
- Audio buffers are borrowed only for the duration of read/write; drivers must
  not retain caller pointers.
- Public audio timeout values are milliseconds; FreeRTOS wrapper timeouts are
  native ticks. Convert with `pdMS_TO_TICKS()` at the board adapter boundary.

## Current limitations
- Global single input/output slots; not thread-safe yet.
- No internal DMA buffer pool or worker tasks yet.
- Board driver owns DMA-safe memory, cache maintenance, peripheral clocks,
  codec setup, ISR/task handoff, and hardware recovery.
- Do not invoke blocking operations from an ISR.
- `start` initializes lazily; `stop` retains driver initialization;
  `unregister` deinitializes.
- FreeRTOS source is not part of the portable CMake target.

## Integration
Add `src/ev_audio.c` to the `embeddedvoice` target in `CMakeLists.txt`.
Compile `platform/freertos/ev_freertos_port.c` only in a FreeRTOS firmware
target, with the project's FreeRTOS include paths and configuration.

Next: fixed-size buffer pool, worker tasks, synchronized state, timeout helpers,
host tests, then an STM32 HAL example once the MCU and codec are selected.
