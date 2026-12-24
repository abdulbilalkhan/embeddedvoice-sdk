#ifndef EV_SOUNDBOX_H
#define EV_SOUNDBOX_H

#include "ev_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Fixed-memory announcement scheduler. All shared access is serialized by
 * the caller-supplied lock pair (RTOS mutex/critical section implementation).
 * Lock callbacks must be safe in the calling context; never call this API
 * from an ISR unless the supplied lock implementation explicitly permits it. */
#define EV_ANNOUNCE_QUEUE_ABI 1u
#define EV_ANNOUNCE_QUEUE_CAPACITY 12u
#define EV_ANNOUNCE_TEXT_MAX 160u

typedef void (*ev_lock_fn)(void *context);

typedef struct {
    uint32_t event_key;       /* Non-zero key enables duplicate coalescing. */
    uint32_t transaction_id;
    uint8_t priority;         /* 0 = routine, 255 = highest. */
    uint8_t reserved[3];
    uint16_t text_length;
    char text[EV_ANNOUNCE_TEXT_MAX];
} ev_announcement_t;

typedef struct {
    uint32_t struct_size;
    uint32_t abi_version;
    ev_lock_fn lock;
    ev_lock_fn unlock;
    void *lock_context;
} ev_announce_queue_config_t;

typedef struct {
    ev_announcement_t entries[EV_ANNOUNCE_QUEUE_CAPACITY];
    uint32_t count;
    uint32_t next_sequence;
    uint32_t sequence[EV_ANNOUNCE_QUEUE_CAPACITY];
    ev_announce_queue_config_t config;
    bool initialized;
} ev_announce_queue_t;

ev_status_t ev_announce_queue_init(ev_announce_queue_t *queue,
                                   const ev_announce_queue_config_t *config);
ev_status_t ev_announce_queue_reset(ev_announce_queue_t *queue);
ev_status_t ev_announce_queue_push(ev_announce_queue_t *queue,
                                   const ev_announcement_t *announcement);
ev_status_t ev_announce_queue_pop(ev_announce_queue_t *queue,
                                  ev_announcement_t *announcement);
uint32_t ev_announce_queue_size(ev_announce_queue_t *queue);

#ifdef __cplusplus
}
#endif
#endif
