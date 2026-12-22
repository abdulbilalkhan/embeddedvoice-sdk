#ifndef EV_AUDIO_H
#define EV_AUDIO_H
#include "ev_types.h"
#ifdef __cplusplus
extern "C" {
#endif
#define EV_AUDIO_ABI_VERSION 1u
typedef enum { EV_AUDIO_INPUT=0, EV_AUDIO_OUTPUT=1 } ev_audio_direction_t;
typedef enum { EV_AUDIO_PCM_S16_LE=1 } ev_audio_sample_format_t;
typedef struct {
    uint32_t sample_rate_hz;
    uint8_t channels;
    ev_audio_sample_format_t sample_format;
    uint16_t frames_per_buffer;
} ev_audio_format_t;
typedef struct {
    void *data;
    size_t capacity_bytes;
    size_t valid_bytes;
    uint32_t timestamp_ms;
} ev_audio_buffer_t;
/* read/write may block up to timeout_ms; UINT32_MAX means wait forever.
 * Drivers must report actual bytes transferred and must not retain buffer pointers. */
typedef struct {
    ev_status_t (*init)(void *, const ev_audio_format_t *);
    ev_status_t (*deinit)(void *);
    ev_status_t (*start)(void *, ev_audio_direction_t);
    ev_status_t (*stop)(void *, ev_audio_direction_t);
    ev_status_t (*read)(void *, ev_audio_buffer_t *, uint32_t, size_t *);
    ev_status_t (*write)(void *, const ev_audio_buffer_t *, uint32_t, size_t *);
} ev_audio_driver_ops_t;
typedef struct {
    uint32_t struct_size;
    uint32_t abi_version;
    ev_audio_direction_t direction;
    ev_audio_format_t format;
    const ev_audio_driver_ops_t *ops;
    void *context;
} ev_audio_device_t;
ev_status_t ev_audio_register(const ev_audio_device_t *device);
ev_status_t ev_audio_unregister(ev_audio_direction_t direction);
ev_status_t ev_audio_start(ev_audio_direction_t direction);
ev_status_t ev_audio_stop(ev_audio_direction_t direction);
ev_status_t ev_audio_read(ev_audio_buffer_t *buffer, uint32_t timeout_ms, size_t *bytes_transferred);
ev_status_t ev_audio_write(const ev_audio_buffer_t *buffer, uint32_t timeout_ms, size_t *bytes_transferred);
bool ev_audio_is_registered(ev_audio_direction_t direction);
#ifdef __cplusplus
}
#endif
#endif
