#ifndef EV_CODEC_H
#define EV_CODEC_H
#include "ev_types.h"
#ifdef __cplusplus
extern "C" {
#endif
#define EV_CODEC_ABI_VERSION 1u

typedef enum {
    EV_CODEC_PCM_S16LE = 1,
    EV_CODEC_AMR_NB = 2,
    EV_CODEC_AMR_WB = 3,
    EV_CODEC_OPUS = 4
} ev_codec_id_t;

typedef enum { EV_CODEC_ENCODE = 1, EV_CODEC_DECODE = 2 } ev_codec_direction_t;

typedef struct {
    ev_codec_id_t codec;
    ev_codec_direction_t direction;
    uint32_t sample_rate_hz;
    uint8_t channels;
    uint16_t frame_duration_ms;
    uint32_t max_input_bytes;
    uint32_t max_output_bytes;
} ev_codec_config_t;

typedef struct {
    ev_status_t (*open)(void *context, const ev_codec_config_t *config,
                        void **session);
    ev_status_t (*process)(void *context, void *session,
                           const uint8_t *input, size_t input_bytes,
                           uint8_t *output, size_t output_capacity,
                           size_t *output_bytes);
    ev_status_t (*reset)(void *context, void *session);
    void (*close)(void *context, void *session);
} ev_codec_ops_t;

typedef struct {
    uint32_t struct_size;
    uint32_t abi_version;
    ev_codec_id_t codec;
    uint32_t supported_directions; /* bit 0 encode, bit 1 decode */
    uint32_t sample_rate_mask;     /* implementation-defined capability bits */
    uint16_t min_frame_duration_ms;
    uint16_t max_frame_duration_ms;
    const ev_codec_ops_t *ops;
    void *context;
} ev_codec_provider_t;

#ifdef __cplusplus
}
#endif
#endif
