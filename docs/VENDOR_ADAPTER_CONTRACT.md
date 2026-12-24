# Vendor adapter contract

A vendor adapter is a small integration package. It must implement the common contracts without leaking vendor headers into common code.

## Required capabilities manifest

- Vendor/board identifier and hardware revision.
- RTOS name/version and tick frequency.
- CPU/ABI, endianness, memory regions, DMA alignment and cache-line size.
- Audio capture/playback channels, sample formats, rates and buffer sizes.
- DMA completion/error semantics and whether callbacks execute in ISR context.
- Modem/transport interface and supported codec modes (including frame duration and packetization).
- TLS trust store and secure credential storage integration.
- Available RAM/flash budget and watchdog constraints.

## Adapter modules

- `ev_osal_<rtos>.c`: locks, worker wakeups, monotonic time and bounded message queue.
- `ev_audio_<board>.c`: DMA-capable buffer pool, capture/playback and explicit ownership.
- `ev_codec_<vendor-or-library>.c`: encode/decode frames, capability query and reset.
- `ev_transport_<modem>.c`: streaming transport, TLS and connection lifecycle.
- `ev_engine_<engine>.c`: streaming STT/TTS provider adapter.

## Threading rules

- Public common APIs are thread-safe only when their documented lock hooks are configured.
- Do not call blocking APIs from an ISR.
- Never hold a core lock while calling vendor callbacks, network I/O, codec processing or application callbacks.
- DMA buffers cannot be reused until completion is observed and ownership is returned.
- Shutdown must stop producers, drain/cancel workers, stop DMA, close transport, then release buffers.

## Initial vendor targets

1. ToneTag EG800A / ThreadX: implement against the actual licensed board and ThreadX SDK headers.
2. Walnut ASR1605 / OSI: obtain the OSI SDK and vendor audio/modem interface definitions first; implement a clean adapter without assuming OSI is ThreadX or a POSIX RTOS.
3. Additional vendors: implement the same adapter contracts and capability manifest; no changes to payment/business logic.
