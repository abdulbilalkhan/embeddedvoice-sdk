#ifndef EV_ENGINE_H
#define EV_ENGINE_H

#include "ev_backend.h"

#ifdef __cplusplus
extern "C" {
#endif

#define EV_ENGINE_ABI_VERSION 1u
#define EV_ENGINE_MAX_REGISTERED 8u

typedef enum {
    EV_ENGINE_MODE_ANY = 0,
    EV_ENGINE_MODE_OFFLINE = 1,
    EV_ENGINE_MODE_ONLINE = 2
} ev_engine_mode_t;

typedef bool (*ev_engine_available_fn)(void *context);

typedef struct {
    uint32_t struct_size;
    uint32_t abi_version;
    const char *name;
    ev_engine_mode_t mode;
    uint8_t priority; /* Lower values are preferred within a mode. */
    void *context;
    ev_engine_available_fn is_available;
    const ev_tts_backend_t *tts;
    const ev_stt_backend_t *stt;
} ev_engine_t;

/* Registration stores a shallow copy. Keep the descriptor and backend objects
 * alive until ev_engine_reset() or ev_deinit(). Register from one control thread. */
ev_status_t ev_engine_register(const ev_engine_t *engine);
ev_status_t ev_engine_select_tts(ev_engine_mode_t preferred_mode,
                                 const char **selected_engine_name);
ev_status_t ev_engine_select_stt(ev_engine_mode_t preferred_mode,
                                 const char **selected_engine_name);
void ev_engine_reset(void);

#ifdef __cplusplus
}
#endif
#endif
