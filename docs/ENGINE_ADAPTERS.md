# Engine adapter strategy

## Runtime selection

`ev_engine.h` introduces a bounded registry of up to eight engines. Each engine declares online/offline mode, priority, availability probe, and optional TTS/STT backend. Selection tries the preferred mode first and falls back to the other mode when no available engine matches. Lower priority numbers win within a mode.

The registry and SDK control-plane APIs are not currently thread-safe. Register/select engines during serialized startup or protect calls with the product's platform mutex. Keep descriptors and backend objects alive until `ev_engine_reset()` or `ev_deinit()`.

## Recommended adapters

| Engine | Role | Target | Notes |
|---|---|---|---|
| Android TextToSpeech | TTS | Android POS | Uses installed system speech services; voice/data availability varies by device. |
| sherpa-onnx | Offline TTS, ASR, VAD and enhancement | Android, Linux, supported embedded application processors | C API is available; compile native binaries per ABI and package model assets separately. |
| Vosk | Offline ASR | Android/Linux/selected ARM | Model size and language coverage vary. |
| Piper | Offline TTS | Linux/selected ARM | Validate current upstream maintenance, model licensing and target builds before bundling. |
| Cloud speech over HTTPS | TTS/ASR | Android/Linux/network-capable gateway | Requires TLS, authentication, timeout, retry and privacy controls. |

Useful upstream references:
- sherpa-onnx C API: https://k2-fsa.github.io/sherpa/onnx/c-api/
- sherpa-onnx build/platform documentation: https://k2-fsa.github.io/sherpa/onnx/
- Vosk: https://alphacephei.com/vosk/
- Piper: https://github.com/rhasspy/piper

## MCU / RTOS guidance

FreeRTOS, Zephyr and ThreadX are scheduling and device-integration layers, not general-purpose neural speech runtimes. On resource-constrained MCUs, use prerecorded WAV/PCM prompts for deterministic payment announcements, optional keyword spotting with a validated small model, or delegate neural TTS/STT to a Linux/Android companion processor or cloud service.

## Acceptance requirements for every adapter

1. No unbounded allocation on real-time paths.
2. Explicit init/deinit and cancellation semantics.
3. Defined thread/task ownership and callback context.
4. Bounded inference and network timeouts.
5. Tested sample rate, channels, PCM format and resampling.
6. Model and binary license inventory.
7. Benchmarks for RAM, flash, CPU, startup latency and end-to-end response time.
8. Fault tests for missing model files, unavailable voices, disconnects and engine crashes.
