#ifndef EV_OSAL_H
#define EV_OSAL_H

#include "ev_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define EV_OSAL_ABI_VERSION 1u

typedef void *ev_mutex_handle_t;
typedef void *ev_queue_handle_t;
typedef void *ev_thread_handle_t;
typedef void (*ev_thread_entry_t)(void *argument);

typedef struct {
    uint32_t struct_size;
    uint32_t abi_version;
    ev_status_t (*mutex_create)(void *context, ev_mutex_handle_t *mutex);
    ev_status_t (*mutex_lock)(void *context, ev_mutex_handle_t mutex,
                              uint32_t timeout_ms);
    void (*mutex_unlock)(void *context, ev_mutex_handle_t mutex);
    void (*mutex_destroy)(void *context, ev_mutex_handle_t mutex);
    ev_status_t (*queue_create)(void *context, uint16_t capacity,
                                uint16_t item_size, ev_queue_handle_t *queue);
    ev_status_t (*queue_send)(void *context, ev_queue_handle_t queue,
                              const void *item, uint32_t timeout_ms);
    ev_status_t (*queue_receive)(void *context, ev_queue_handle_t queue,
                                 void *item, uint32_t timeout_ms);
    void (*queue_destroy)(void *context, ev_queue_handle_t queue);
    ev_status_t (*thread_create)(void *context, const char *name,
                                 ev_thread_entry_t entry, void *argument,
                                 uint32_t stack_bytes, uint8_t priority,
                                 ev_thread_handle_t *thread);
    void (*thread_join_or_delete)(void *context, ev_thread_handle_t thread);
    void (*sleep_ms)(void *context, uint32_t milliseconds);
    uint64_t (*monotonic_ms)(void *context);
    void *context;
} ev_osal_ops_t;

/* Install once during single-threaded startup, before creating SDK workers.
 * The SDK does not own the RTOS kernel or its scheduler. */
ev_status_t ev_osal_install(const ev_osal_ops_t *ops);
const ev_osal_ops_t *ev_osal_get(void);
void ev_osal_reset(void);

#ifdef __cplusplus
}
#endif
#endif
