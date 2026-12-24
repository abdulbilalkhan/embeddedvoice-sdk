# Android POS integration

The Android target should be distributed as an AAR with Kotlin and Java-friendly APIs, while the portable C core is packaged through the Android NDK per ABI (arm64-v8a first; armeabi-v7a only where required).

## Recommended engine path

- Android `TextToSpeech` for device-provided speech synthesis. Check initialization, installed voice data and language availability at runtime.
- sherpa-onnx Android native libraries for offline ASR/TTS where device CPU/RAM budgets permit.
- Android `AudioRecord` / `AudioTrack` or the POS vendor's audio service for PCM I/O.
- Cloud adapters only behind a configurable provider interface with TLS, timeouts and explicit privacy policy.

## Integration checklist

- Request `RECORD_AUDIO` only when microphone capture is used.
- Handle Android runtime permission denial and lifecycle changes.
- Do not initialize audio engines on the main/UI thread.
- Keep transaction confirmation playback independent from network availability.
- Test vendor-specific Android builds and audio focus/routing on actual terminals.

The Android AAR and NDK packaging are not yet included in this modernization increment. This document defines the integration contract; do not advertise Android artifacts as published until CI builds and device tests pass.
