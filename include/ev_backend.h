#ifndef EV_BACKEND_H
#define EV_BACKEND_H

#include "ev_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*ev_backend_event_fn)(void *event_user_data,
                                    const ev_event_t *event);

typedef struct {
    const char *name;
    void *context;
    ev_status_t (*speak)(void *context, uint32_t session_id,
                         const char *text, size_t text_length);
    ev_status_t (*stop)(void *context, uint32_t session_id);
} ev_tts_backend_t;

typedef struct {
    const char *name;
    void *context;
    ev_status_t (*start)(void *context, uint32_t session_id);
    ev_status_t (*stop)(void *context, uint32_t session_id);
} ev_stt_backend_t;

#ifdef __cplusplus
}
#endif

#endif
