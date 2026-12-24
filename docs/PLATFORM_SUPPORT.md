# Platform support and validation matrix

This is a target architecture matrix, not a claim that every port is already implemented or hardware-certified.

| Platform | Intended integration | Current repository status | Validation needed |
|---|---|---|---|
| Host Linux | CMake portable core and fake audio drivers | Host build target | GCC/Clang, sanitizers |
| Android POS | Kotlin/Java AAR + JNI/native core + Android audio/TTS | Integration design; Android build not yet validated | API levels, ABI splits, device TTS, microphone permissions |
| FreeRTOS | Existing queue/mutex/task/delay adapter | Starter adapter exists | FreeRTOS kernel versions, ESP-IDF, STM32 board/codec |
| Zephyr | Native kernel and audio-device integration | Port design only | Zephyr LTS, board DTS, I2S/codec |
| Azure RTOS / ThreadX | Native TX queue/mutex/thread adapter | Port design only | ThreadX version, memory pools, board audio |
| Embedded Linux | ALSA or vendor audio HAL | Adapter design only | ALSA device matrix, ARMv7/AArch64 |
| Other RTOS | Portable core plus application-supplied OS/audio port | Extension contract | Per-RTOS port tests |

## Hardware boundary

The board integration owns I2S/PDM/SAI, codec setup, DMA-safe buffers, cache coherency, interrupt-to-task handoff, amplifier controls, watchdog policy and power management. The SDK accepts PCM buffers and does not assume a particular codec.

## POS and Soundbox profile

- 16 kHz mono capture is a practical baseline for command recognition; playback formats should follow the codec and voice engine.
- Payment announcement playback must be asynchronous and higher priority than noncritical prompts.
- Keep a small pre-recorded emergency prompt set available when inference or connectivity fails.
- Do not allow speech work to delay payment authorization or receipt state transitions.
- Measure cold-start time, queue latency, playback start latency, underruns, CPU load, peak RAM and reconnect behavior on actual hardware.
