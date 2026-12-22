#ifndef EV_CONFIG_H
#define EV_CONFIG_H

#include "ev_platform.h"
#include "ev_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define EV_CONFIG_VERSION 1u

typedef struct {
    uint32_t struct_size;
    uint32_t version;
    ev_platform_ops_t platform;
    ev_event_callback_t event_callback;
    ev_text_callback_t text_callback;
    void *callback_user_data;
} ev_config_t;

#define EV_CONFIG_INIT { sizeof(ev_config_t), EV_CONFIG_VERSION, { 0 }, 0, 0, 0 }

#ifdef __cplusplus
}
#endif

#endif
