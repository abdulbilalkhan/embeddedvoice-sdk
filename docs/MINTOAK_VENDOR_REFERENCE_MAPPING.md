# Mintoak vendor reference mapping (repository evidence)

This file maps the supplied **Mintoak Soundbox · Vendor SDK Reference** (4 pages; verified against ToneTag `tonetag_soundbox` SDK V1.0.3 and Walnut `mintoak-soundbox`) into implementation decisions for the portable voice HAL. It is a source inventory, not a claim that these functions have been linked or validated in this SDK.

## 1. Shared design boundary

The portable core owns:
- Payment-event announcement scheduling, deduplication, expiry and transaction correlation.
- Voice session state, common capture/playback contracts and error model.
- Codec selection policy and bounded audio-frame queues.
- Streaming STT/TTS provider interface, cancellation and offline policy.
- Metrics and redacted diagnostics.

Vendor adapters own:
- RTOS task/lock/queue/timer primitives.
- Mic/speaker/audio HAL calls and DMA/cache behavior.
- Codec implementations and modem/network socket/TLS integration.
- Vendor-specific audio start/stop lifecycle and callback adaptation.

Do not put vendor symbols or vendor header types in common public headers.

## 2. ToneTag EG800A / EG800AKCNLC / ThreadX

Verified public facade:
- `tt_main/inc/tt_hal_api.h`: `tt_task_create`, `tt_task_delete`, `tt_task_sleep_ms`, `tt_task_sleep_s`, `tt_app_register_entry`.
- `tt_main/inc/tt_app.h`: MQTT and network status/callback facade.
- `tt_main/inc/m_audio.h`, `tt_audio_player.h`: file/buffer playback, volume/amplifier controls and language amount-to-clip helpers.
- `tt_main/inc/tt_logs.h`: logging macros.

Verified in prebuilt `common/lib/threadx.lib` but not publicly declared:
- `ql_record_amr`, `ql_record_amr_stop`, `mic_tune_es8311_open`, `ql_codec_choose`.
- `ql_play_amr`, `ql_play_amr_stream_buffer`, `ql_play_mp3_stream_buffer`, `ql_audio_track_close`.
- `minimal_ws_create`, `minimal_ws_send_text`, `minimal_ws_send_binary`, `minimal_ws_send_ping`, `minimal_ws_destroy`.

Known codec/audio facts:
- ES8311 is the board audio codec.
- MP3 file/buffer playback is public; internal AMR record and AMR stream playback symbols exist in the static library.
- PCM16 capture and Opus are not exposed by the inspected V1.0.3 public SDK.
- Direct DMA/I2S and ES8311 register APIs are not publicly exposed.
- Raw Quectel ThreadX headers, mutex/semaphore/message queue/tick APIs, raw sockets/TLS context APIs, EG800AKCNLC modem manual and ES8311 guide are absent from the supplied release.

Implementation rule:
- Build a supported adapter first around public `tt_task_*` and public playback APIs.
- Do not call undocumented `ql_*` or `minimal_ws_*` symbols from production code until ToneTag provides declarations, ABI/signature confirmation, error semantics and redistribution permission. Symbol presence in a static library is not a stable public API contract.
- Do not claim raw DMA control or PCM capture for this board until the vendor exposes and documents it.
- If AMR recording/streaming is required, obtain official headers and confirm codec mode, frame duration, buffer ownership, callback threading and stop semantics.
- If TLS WebSocket is required, obtain supported public APIs or implement it only over a documented socket/TLS interface; the inspected public facade does not expose those contexts.

## 3. Walnut ASR1605 / ZX600CH-8 / OSI

Verified RTOS headers:
- `components/inc/osi_api.h`: thread, mutex, semaphore, message queue, flags, timer, work queue, allocator and tick APIs (`osiThreadCreate`, `osiMutex*`, `osiSemaphore*`, `osiMessageQueue*`, `osiFlag*`, `osiTimer*`, `osiWorkQueue*`, `osiMalloc/osiFree`, `osiGetTicks`).
- `components/inc/osi_fifo.h`, `osi_compiler.h`: FIFO and compiler helpers.
- Walnut wrappers in `wm_src/wm_lib/Inc/sc_os.h`, `zx_api.h`.

Verified audio declarations and exported symbols:
- `components/inc/audio_api.h`: `pcmRecordingStart`, `wavRecordingStart`, `recordingStop`.
- AMR playback: `amrPlayStart`, `amrPlayBuffer`, `amrPlayStop`.
- MP3 streaming/file playback: `mp3PlayStart`, `mp3StreamPlay`, `mp3PlayStop`.
- PCM/WAV playback: `auPlayPcmStream`, `auPlayPcmStreamEx`, `auPlayPcmStop`, `auPlayWavFile`.
- Codec/gain/state callbacks: `auCodecConfig`, `auPlayVolumeSet`, `auPlaySoftGainSet`, `AudioPlayStateSetCallback`, `SSP_BindSpeakerPA_CB`.
- On-device TTS player declarations: `ttsPlayerInit`, `ttsPlayText`, `ttsPlayTextEx`, `ttsOutputPcmData`. Voice-bank availability/quality/locale support must be confirmed on the actual kernel image.

Network:
- `components/inc/at_api.h`: `atCmdSendWaitResp`.
- `platform_net_socket.h` exposes lwIP sockets; `nettype_tls.h` and `httpclient.h` expose mbedTLS-related interfaces.
- This is a plausible basis for a portable RFC 6455 WSS transport, but it is not itself a WebSocket implementation. Validate TLS configuration, certificate verification, socket behavior and memory footprint on target.

Known gaps:
- `acm_audio_def.h` is missing although audio option flags are referenced.
- Official ASR1605 / ZX600CH-8 OpenCPU OSI and AT reference manual is missing.
- Mic population on board revision APC_260216 (or AI revision), PCM sample rate/frame size, AMR-NB encoder availability and TTS voice bank need vendor confirmation.

Implementation rule:
- Walnut is the first target for a real OSAL adapter because the OSI synchronization primitives are present in the supplied SDK.
- Implement mic capture and speaker streaming using documented audio APIs, but confirm callback context, data lifetime, frame size, sample rate, format and stop behavior before wrapping them.
- Implement WSS over lwIP + mbedTLS only after validating the exact SDK headers and TLS trust-store setup. Do not treat HTTP client APIs as WebSocket APIs.
- AMR-NB/WB playback is reported; hardware AMR encoding is not confirmed. Codec negotiation must distinguish encode and decode capability.

## 4. Codec and transport policy

- Keep audio frames format-tagged: codec, sample rate, channels, frame duration, payload length and monotonic timestamp.
- Negotiate from the intersection of board capture/encode capability, modem path, server capability and configured policy.
- AMR-NB/WB and Opus are optional codec adapters; do not hardwire Opus where board SDK does not expose it.
- PCM16 remains a local DSP / supported-board interface, not the default cellular wire format.
- Track actual bytes on wire including WebSocket/TLS/IP overhead. Do not publish a fixed compression ratio as a product guarantee.

## 5. Implementation sequence

1. Add common OSAL and audio-frame/codec/transport interfaces with no vendor includes.
2. Implement Walnut OSI synchronization and audio adapter from the documented public headers; gate uncertain board capabilities behind runtime capability flags.
3. Implement ToneTag public facade adapter; leave undocumented library symbols behind a disabled experimental compile option until vendor documentation is received.
4. Add codec adapters based on verified encode/decode capabilities and streaming WSS transport on Walnut first.
5. Add provider streaming STT/TTS interfaces and one real provider implementation; define online/offline policy and payment-safe prerecorded prompt fallback.
6. Add concurrency, frame-lifetime, bandwidth, reconnect, latency and hardware-in-loop tests.

## 6. Vendor follow-up checklist

### ToneTag
Request public headers for RTOS mutex/semaphore/message queue/tick primitives, mic capture (AMR or PCM16), AMR/MP3 streaming playback and minimal WebSocket client; request EG800AKCNLC modem and ES8311 documentation.

### Walnut
Request `acm_audio_def.h`, microphone-population confirmation for target PCB revision, `pcmRecordingStart` sample rate/frame/callback lifetime details, AMR-NB encoder availability and the official ASR1605/ZX600CH-8 OSI + AT manual.

## 7. Safety and release constraints

- No private static-library symbols in the default production build.
- No assumed DMA control where driver owns DMA internally.
- No shared callback state without RTOS synchronization and documented callback context.
- No bundled codec/engine binary until license, redistribution and security review are complete.
- No claims of vendor support until built against that vendor's exact SDK and exercised on hardware.
