#include "ev_soundbox.h"

#include <string.h>

static void queue_lock(ev_announce_queue_t *q)
{
    if (q->config.lock != NULL) q->config.lock(q->config.lock_context);
}

static void queue_unlock(ev_announce_queue_t *q)
{
    if (q->config.unlock != NULL) q->config.unlock(q->config.lock_context);
}

ev_status_t ev_announce_queue_init(ev_announce_queue_t *q,
                                   const ev_announce_queue_config_t *config)
{
    if (q == NULL || config == NULL ||
        config->struct_size < sizeof(*config) ||
        config->abi_version != EV_ANNOUNCE_QUEUE_ABI ||
        ((config->lock == NULL) != (config->unlock == NULL))) {
        return EV_STATUS_INVALID_ARGUMENT;
    }
    memset(q, 0, sizeof(*q));
    q->config = *config;
    q->initialized = true;
    return EV_STATUS_OK;
}

ev_status_t ev_announce_queue_reset(ev_announce_queue_t *q)
{
    if (q == NULL || !q->initialized) return EV_STATUS_NOT_INITIALIZED;
    queue_lock(q);
    q->count = 0u;
    q->next_sequence = 0u;
    memset(q->entries, 0, sizeof(q->entries));
    memset(q->sequence, 0, sizeof(q->sequence));
    queue_unlock(q);
    return EV_STATUS_OK;
}

ev_status_t ev_announce_queue_push(ev_announce_queue_t *q,
                                   const ev_announcement_t *a)
{
    uint32_t i, insert_at;
    ev_announcement_t copy;

    if (q == NULL || !q->initialized) return EV_STATUS_NOT_INITIALIZED;
    if (a == NULL || a->text_length == 0u ||
        a->text_length >= EV_ANNOUNCE_TEXT_MAX ||
        a->text[a->text_length] != '\0') return EV_STATUS_INVALID_ARGUMENT;

    copy = *a;
    queue_lock(q);

    /* Replace a pending event with the same key rather than announcing stale
     * balance/status information multiple times. Preserve its queue age. */
    if (copy.event_key != 0u) {
        for (i = 0u; i < q->count; ++i) {
            if (q->entries[i].event_key == copy.event_key) {
                q->entries[i] = copy;
                queue_unlock(q);
                return EV_STATUS_OK;
            }
        }
    }

    if (q->count == EV_ANNOUNCE_QUEUE_CAPACITY) {
        queue_unlock(q);
        return EV_STATUS_BUSY;
    }

    insert_at = q->count;
    for (i = 0u; i < q->count; ++i) {
        if (copy.priority > q->entries[i].priority) {
            insert_at = i;
            break;
        }
    }
    for (i = q->count; i > insert_at; --i) {
        q->entries[i] = q->entries[i - 1u];
        q->sequence[i] = q->sequence[i - 1u];
    }
    q->entries[insert_at] = copy;
    q->sequence[insert_at] = q->next_sequence++;
    ++q->count;
    queue_unlock(q);
    return EV_STATUS_OK;
}

ev_status_t ev_announce_queue_pop(ev_announce_queue_t *q,
                                  ev_announcement_t *a)
{
    uint32_t i;
    if (q == NULL || !q->initialized) return EV_STATUS_NOT_INITIALIZED;
    if (a == NULL) return EV_STATUS_INVALID_ARGUMENT;

    queue_lock(q);
    if (q->count == 0u) {
        queue_unlock(q);
        return EV_STATUS_NOT_SUPPORTED;
    }
    *a = q->entries[0];
    for (i = 1u; i < q->count; ++i) {
        q->entries[i - 1u] = q->entries[i];
        q->sequence[i - 1u] = q->sequence[i];
    }
    --q->count;
    queue_unlock(q);
    return EV_STATUS_OK;
}

uint32_t ev_announce_queue_size(ev_announce_queue_t *q)
{
    uint32_t count;
    if (q == NULL || !q->initialized) return 0u;
    queue_lock(q);
    count = q->count;
    queue_unlock(q);
    return count;
}
