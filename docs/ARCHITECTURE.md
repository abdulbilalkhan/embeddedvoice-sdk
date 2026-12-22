# Architecture – Stage 1

```text
Product application
       |
       v
Public C API (ev_sdk.h)
       |
       v
Portable SDK core (C11)
       |
       +---- TTS backend contract
       |
       +---- STT backend contract
       |
       +---- Platform hooks (logging / tick)
```

The core intentionally has no FreeRTOS headers or dependencies. An RTOS adapter and hardware audio layer will be added in later stages.

## Current constraints

- Single global SDK instance.
- No thread-safety guarantee yet.
- No internal task, queue, mutex, audio buffer, or heap allocator.
- Backends must define their own execution and lifetime rules.
- Callback text is borrowed and must be copied by the application if it needs to retain it.

These constraints are deliberate for the initial API foundation and must be addressed before production deployment.
