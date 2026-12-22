# EmbeddedVoice SDK

A portable C11 voice SDK foundation for RTOS-based Soundbox, POS and IoT devices.

## Status

**Stage 1 – API and core foundation (starter implementation).**

This repository currently defines the SDK's public interfaces and a small core implementation. It does **not** yet include audio drivers, speech engines, a FreeRTOS adapter, or production hardware validation.

## Design goals

- Portable C11 core with no direct RTOS dependency.
- Pluggable TTS and STT backends.
- Offline and online engines can be integrated behind the same backend contracts.
- Explicit platform hooks for logging and time.
- Small, statically allocated core context; no heap allocation in the Stage 1 core.

## Build and test

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

A C compiler and CMake 3.16+ are required.

## Current API surface

- SDK initialization and shutdown
- TTS backend registration and speak/stop requests
- STT backend registration and start/stop requests
- Backend-to-application event delivery
- Backend-to-application recognized-text delivery

The backend implementations are supplied by the platform/product integration.

## Integration boundary

The SDK core does not own microphone or speaker hardware. A product integration must provide audio capture/playback, scheduling, synchronization, and the selected speech engine. These are planned for later stages.

## Licensing

The intended commercial model is dual licensing. Do not distribute this starter repository commercially until the licensing terms, contributor ownership, and third-party dependency licenses have been reviewed. See `COMMERCIAL-LICENSE-TEMPLATE.md`.

The repository's source files are not accompanied by the full GPL license text in this starter package. Choose and add the final license files only after the licensing model is legally confirmed.
