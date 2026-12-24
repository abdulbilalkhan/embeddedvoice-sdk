# POS and payment Soundbox integration

## Transaction announcement flow

1. Payment application receives an authoritative success event from its payment stack.
2. It enqueues a short, sanitized announcement with a transaction correlation ID.
3. A bounded playback worker resolves a prerecorded prompt or selected TTS engine.
4. The audio HAL plays PCM through the configured codec/amplifier.
5. Completion/failure is reported asynchronously; failures may use a prerecorded fallback.

The voice SDK must never decide whether a payment succeeded. Only the payment application may submit a success announcement after validating its own payment result.

## Queue policy

- Payment success: highest priority.
- Device status and operational prompts: normal priority.
- Marketing or optional prompts: low priority and discardable.
- Coalesce duplicate transaction events using the payment application's event ID.
- Bound queue length and define overflow behavior; do not silently allocate without limit.

## Privacy and security

Do not pass PAN, CVV, PIN, OTP, access tokens or raw payment payloads to TTS/STT providers. Prefer amount + currency + approved merchant wording only. Use TLS with certificate validation for cloud adapters, protect credentials in platform secure storage, and make cloud processing opt-in/configurable.

## Offline behavior

For reliable payment confirmation, ship localized prerecorded prompts for the most common messages. Online TTS/STT is an enhancement, not a dependency for basic payment-success playback.
