# Walnut OSI adapter integration

The portable bridge is compiled without Walnut vendor headers. This is intentional: it prevents OSI typedefs and ABI changes from leaking into common SDK code.

## Binding to the supplied SDK

Implement the callbacks declared by `ev_walnut_osi_bindings_t` in a product-owned source file that includes the exact Walnut SDK headers:

| Bridge callback | SDK API family identified in reference |
|---|---|
| mutex create/lock/unlock/delete | `osiMutex*` |
| queue create/put/get/delete | `osiMessageQueue*` |
| thread create/delete | `osiThreadCreate` and matching thread deletion API |
| sleep | OSI sleep/timer API selected by firmware integration |
| get ticks | `osiGetTicks` |
| ticks to milliseconds | Convert using the actual OSI tick frequency for this firmware |

The reference identifies these APIs but does not provide all native C signatures, typedefs, return-code definitions or the target tick frequency. Therefore this repository deliberately does not guess those declarations. The bridge callback implementations must translate native OSI return values to `ev_status_t`.

## Integration example

The application creates an `ev_walnut_osi_bindings_t`, assigns the bridge functions, then calls `ev_walnut_osi_install(&bindings)` once during startup before starting SDK worker threads.

The vendor bridge should:
- Use the exact OSI SDK version shipped with the ASR1605 firmware.
- Convert millisecond timeouts to OSI ticks with overflow-safe rounding.
- Define and document whether timeout zero means non-blocking.
- Ensure thread stack units are converted correctly (bytes versus OSI words).
- Map OSI timeout, deleted-object and allocation failures distinctly where possible.
- Use a monotonic tick source and handle tick wraparound.
- Never call blocking OSI APIs from an ISR.
- Stop/join workers and destroy queues/mutexes before calling uninstall.

## Audio and transport are separate adapters

This OSAL bridge does not itself implement microphone capture, AMR encoding, playback, lwIP sockets, TLS or WebSocket framing. Those are separate interfaces. Before implementing Walnut audio calls, confirm microphone population, PCM sample rate, frame length, callback context and buffer lifetime for the actual PCB revision. Before enabling WSS, validate the exact mbedTLS version, trust-store configuration, certificate verification and memory budget.

## Build

The generic bridge is included in the default CMake build and has no Walnut header dependency. The product bridge source that binds real OSI APIs belongs in the firmware integration project and should be compiled against the vendor's licensed SDK.
