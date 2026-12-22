#ifndef EV_INTERNAL_H
#define EV_INTERNAL_H

#include "ev_sdk.h"

typedef struct {
    bool initialized;
    ev_config_t config;
    ev_tts_backend_t tts_backend;
    ev_stt_backend_t stt_backend;
    bool has_tts_backend;
    bool has_stt_backend;
} ev_context_t;

ev_context_t *ev_get_context(void);
void ev_log(ev_log_level_t level, const char *message);

#endif
