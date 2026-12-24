# EmbeddedVoice SDK

Portable voice infrastructure for POS terminals, payment Soundboxes and embedded products.

## Development status

**Modernization in progress on `feat/cross-platform-engine-adapters`.** The portable C11 core, PCM16 audio contract, FreeRTOS primitive adapter and initial engine-selection layer are under active development. This branch is not yet a production release. The `main` branch is intentionally unchanged.

## Targets

- Android POS: Kotlin/Java library integration and native C core.
- FreeRTOS: ESP-IDF and MCU firmware integrations.
- Zephyr RTOS: device/codec integration through Zephyr drivers.
- Azure RTOS / ThreadX: native RTOS synchronization and task integration.
- Embedded Linux: ALSA/PulseAudio or board-vendor audio HAL.
- Other RTOSes: implement the small platform-port contract; the core remains RTOS-independent.

An RTOS kernel does not automatically provide a speech engine. Neural TTS/STT generally requires a capable application processor, DSP/NPU or network connection. Tiny MCUs should use prerecorded prompts, compact command/keyword models, or a companion processor.

## Build and test (portable host core)

```sh
cmake -S . -B build -DEV_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

C11 and CMake 3.16+ are required. Optional platform adapters are built only in their native SDK/toolchain environments.

## Core API

- `ev_init()` / `ev_deinit()`
- TTS and STT backend contracts
- PCM16 input/output device abstraction
- Runtime engine registration and online/offline preference with fallback
- Event and recognition callbacks

See [architecture](docs/ARCHITECTURE.md), [platform support](docs/PLATFORM_SUPPORT.md), [engine integration](docs/ENGINE_ADAPTERS.md), and [POS/Soundbox integration](docs/POS_SOUNDBOX.md).

## Engine strategy

The SDK provides stable adapter contracts rather than forcing a single vendor. Candidate integrations include Android TextToSpeech, sherpa-onnx (offline ASR/TTS/VAD/enhancement), Vosk (offline ASR), Piper (offline TTS), and HTTPS cloud speech services. Third-party engines remain optional dependencies and must pass license, target-architecture, memory and latency reviews before being advertised as supported.

## Safety and reliability

Never block payment authorization or transaction-state threads on speech generation. Queue announcements asynchronously, bound queue and buffer sizes, prioritize payment confirmations, and provide prerecorded fallback prompts. Avoid transmitting cardholder data, PINs, authentication secrets or full transaction payloads to speech providers.

## Licensing

Review `COMMERCIAL-LICENSE-TEMPLATE.md` and every third-party engine/model license before redistribution. The template is not a legal agreement.
