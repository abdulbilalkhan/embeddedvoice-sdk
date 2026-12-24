# Android POS integration

A first Android library module now lives in `embeddedvoice-android/`. It exposes `EmbeddedVoiceTts`, a Kotlin facade over Android's system `TextToSpeech` engine. It supports asynchronous initialization, language selection, speech-rate configuration, queue/flush playback, utterance callbacks and deterministic shutdown.

## Build

From the `android/` directory, with JDK 17 and Android SDK installed:

```sh
gradle :embeddedvoice-android:assembleRelease
```

The output AAR is generated under `embeddedvoice-android/build/outputs/aar/`.

## Runtime notes

- The app must check voice/language availability on the actual terminal; speech data may need installation by the device vendor/user.
- Android system TTS is a TTS engine only. It does not provide a guaranteed offline STT implementation.
- If microphone recognition is needed, the host app must request `RECORD_AUDIO` at runtime and select a speech recognizer/provider explicitly.
- Do not initialize or synthesize on the main thread for transaction-critical flows.
- Device/vendor audio focus and routing policies remain the host application's responsibility.

The Android module is not yet wired through JNI to the portable C backend registry, and no Android SDK build/device test has been run in this environment. Treat it as an initial usable Kotlin adapter, not a certified POS release.
