# Mintoak Soundbox Voice Core — implementation plan

## Objective

Build one reusable voice and announcement backend for payment soundboxes. Vendor-specific hardware, modem, codec libraries and RTOS APIs must terminate at adapter boundaries. Payment/business behavior must not fork per vendor.

## Known gaps in the starter SDK

- STT/TTS entry points are backend dispatch wrappers; they do not implement recognition, synthesis, streaming or network protocols.
- PCM audio abstraction alone is not a cellular audio pipeline.
- The current global backend/audio slots are not safe for concurrent RTOS callers without an integration-provided synchronization policy.
- The starter contains no production DMA lifecycle, codec implementation, WebSocket/TLS client, reconnect policy or bounded payment-announcement scheduler.
- The new soundbox queue in this branch is only a deterministic fixed-memory scheduling primitive. It is not a complete payment workflow or audio player.

## Target architecture

```
Payment events / POS application
          |
  Common announcement API
          |
  Bounded priority queue + deduplication
          |
  Common session/state machine
          |
  Voice pipeline (common)
   |          |           |
  TTS       STT       prompt assets
   |          |           |
  Codec abstraction (AMR-NB / AMR-WB / Opus / PCM as supported)
          |
  Audio frame interface (bounded buffers, ownership, timestamps)
          |
  Transport abstraction (WebSocket/TLS or vendor modem voice path)
          |
  Vendor adapter: board + modem + codec + DMA
          |
  RTOS adapter: ThreadX / Walnut OSI / FreeRTOS / Zephyr / future RTOS
```

Only the bottom adapters should know vendor SDK types. The common core must not include ThreadX, OSI, FreeRTOS or Zephyr headers.

## Required interfaces and work packages

### A. RTOS/OSAL
- Mutex/critical-section abstraction, bounded queue, event wait, monotonic clock and worker/task notification.
- No callback or state mutation from ISR context unless an API explicitly documents ISR safety.
- All shared state protected; callbacks invoked outside internal locks.
- Walnut OSI adapter can be implemented first because the supplied reference confirms public mutex, semaphore, message queue, timer, work-queue and tick APIs in `components/inc/osi_api.h`. ToneTag's public facade exposes task create/delete/sleep but not public mutex/semaphore/queue/tick primitives; do not use undocumented `ql_rtos_*` symbols until ToneTag supplies headers and ABI guarantees. Add FreeRTOS and Zephyr adapters after these first two target integrations.

### B. Audio and DMA
- DMA-capable aligned static buffer pools; explicit acquire/submit/complete/release ownership.
- ISR does minimal work: capture completion, enqueue descriptor, wake worker.
- No heap allocation in steady-state audio path.
- Backpressure, overrun/underrun counters and bounded timeouts.
- Hardware-specific DMA/cache maintenance remains in the board adapter.

### C. Codec and bandwidth
- Negotiate/configure a codec from the modem/network and remote service capabilities.
- Support adapter contracts for AMR-NB, AMR-WB and Opus; PCM retained only for local DSP or transports that explicitly require it.
- Do not assume a single fixed bitrate: AMR modes, Opus configuration, packet framing, headers and silence suppression change actual traffic.
- For reference, mono 16 kHz signed 16-bit PCM is 256 kbit/s (32,000 bytes/s before transport overhead). Compare measured on-wire rates on target modems.
- Codec libraries are optional, separately versioned dependencies. Their licenses and redistribution terms must be reviewed before bundling.

### D. Streaming transport and speech engines
- Streaming STT/TTS session API with start, write-frame, receive-event, cancel and close.
- WebSocket/TLS adapter with certificate validation, bounded send/receive queues, ping/pong, reconnect/backoff, timeouts and cancellation.
- Online and offline engines implement the same request/result contracts. Offline fallback must be an explicit policy, not a silent behavior change.
- Credentials and payment data must never be logged. Use platform secure storage and certificate/key rotation policy.

### E. Payment announcement reliability
- Bounded priority queue, duplicate coalescing, expiry/deadline, transaction correlation and interruption policy.
- Payment success/failure/settlement prompts must use deterministic approved text or recorded prompts; do not depend on cloud TTS for critical confirmation.
- Persist/replay policy must be agreed with the payment product team; avoid replaying stale transaction announcements after reboot.
- Acknowledge an announcement only after the product-defined playback completion condition.

## Initial implementation in this branch

- Adds a fixed-memory announcement queue with priority ordering and duplicate coalescing.
- Lock/unlock hooks allow a product RTOS adapter to serialize concurrent callers.
- Adds a host test for priority ordering and deduplication.
- Does not claim DMA, codec, WebSocket, STT/TTS engine or vendor RTOS support is complete.

## Validation gates before production

1. Unit tests: queue saturation, invalid input, duplicate replacement, priority ordering, reset, concurrent producers/consumer, wraparound.
2. Host sanitizers: address/undefined behavior and thread sanitizer where supported.
3. Hardware: DMA stress, cache coherency, audio underrun/overrun, long-running soak and watchdog behavior.
4. Network: weak 2G/4G, packet loss, jitter, reconnect, TLS expiry, offline transition and bounded memory.
5. Speech: latency, WER, false activation, noise, supported languages, voice quality and prompt intelligibility.
6. Security/compliance: threat model, secure boot/update assumptions, TLS validation, secret handling, dependency SBOM and legal review of every bundled codec/engine.

## Vendor integration contract

Each vendor integration supplies a board profile describing audio sample rates, microphone/speaker topology, DMA/cache requirements, modem codec capabilities, transport path, RTOS version, memory budget and interrupt priorities. The common SDK consumes capabilities; it does not infer them from a product name.

## Licensing and ownership

This branch adds original interface and scheduler code only. It does not copy vendor SDK code or third-party codec implementations. Before distribution, confirm repository ownership, contribution provenance, final license choice and all dependency license obligations with the responsible legal/compliance reviewer. This document is engineering guidance, not a legal opinion.
