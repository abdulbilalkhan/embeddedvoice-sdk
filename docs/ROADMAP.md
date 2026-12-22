# Roadmap

## Stage 1 – API foundation
- [x] Public C API and backend contracts
- [x] Portable C11 core
- [x] CMake build and smoke test
- [ ] Validate on supported host compilers and CI

## Stage 2 – Audio and RTOS integration
- [ ] Audio input/output abstraction
- [ ] FreeRTOS adapter (tasks, queues, mutexes)
- [ ] Buffer ownership and streaming model
- [ ] STM32 reference integration

## Stage 3 – TTS
- [ ] Offline TTS backend evaluation and license review
- [ ] Online TTS transport adapter
- [ ] Streaming audio output and cancellation
- [ ] Latency, memory and CPU benchmarks

## Stage 4 – STT
- [ ] Offline command recognition backend
- [ ] Online streaming STT adapter
- [ ] Partial/final result semantics
- [ ] Noise, timeout and reconnect handling

## Stage 5 – Product readiness
- [ ] Multi-session policy
- [ ] Thread-safety and deterministic resource ownership
- [ ] Fault injection and soak tests
- [ ] Hardware compatibility matrix
- [ ] API/ABI versioning and release process
