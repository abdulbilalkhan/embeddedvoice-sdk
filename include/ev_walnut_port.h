#ifndef EV_WALNUT_PORT_H
#define EV_WALNUT_PORT_H
/* Walnut OSI bridge. This header deliberately avoids including vendor headers.
 * Implement the bridge callbacks in a translation unit that includes the exact
 * licensed Walnut OSI SDK headers for the target firmware revision. */
#include "ev_osal.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    ev_status_t (*mutex_create)(void *, ev_mutex_handle_t *);
    ev_status_t (*mutex_lock)(void *, ev_mutex_handle_t, uint32_t);
    void (*mutex_unlock)(void *, ev_mutex_handle_t);
    void (*mutex_delete)(void *, ev_mutex_handle_t);
    ev_status_t (*queue_create)(void *, uint16_t, uint16_t, ev_queue_handle_t *);
    ev_status_t (*queue_put)(void *, ev_queue_handle_t, const void *, uint32_t);
    ev_status_t (*queue_get)(void *, ev_queue_handle_t, void *, uint32_t);
    void (*queue_delete)(void *, ev_queue_handle_t);
    ev_status_t (*thread_create)(void *, const char *, ev_thread_entry_t,
                                 void *, uint32_t, uint8_t, ev_thread_handle_t *);
    void (*thread_delete)(void *, ev_thread_handle_t);
    void (*sleep_ms)(void *, uint32_t);
    uint64_t (*ticks_to_ms)(void *, uint32_t);
    uint32_t (*get_ticks)(void *);
    void *vendor_context;
} ev_walnut_osi_bindings_t;

/* Bindings are explicit to avoid guessing OSI SDK typedefs/signatures across
 * Walnut firmware revisions. Each bridge must translate native return codes. */
ev_status_t ev_walnut_osi_install(const ev_walnut_osi_bindings_t *bindings);
void ev_walnut_osi_uninstall(void);

#ifdef __cplusplus
}
#endif
#endif
