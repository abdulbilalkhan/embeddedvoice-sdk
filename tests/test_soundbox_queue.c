#include "ev_soundbox.h"

#include <assert.h>
#include <string.h>

static void make_item(ev_announcement_t *a, uint32_t key,
                      uint8_t priority, const char *text)
{
    size_t n = strlen(text);
    memset(a, 0, sizeof(*a));
    a->event_key = key;
    a->priority = priority;
    a->text_length = (uint16_t)n;
    memcpy(a->text, text, n + 1u);
}

int main(void)
{
    ev_announce_queue_t q;
    ev_announce_queue_config_t cfg = {
        sizeof(cfg), EV_ANNOUNCE_QUEUE_ABI, 0, 0, 0
    };
    ev_announcement_t a, out;

    assert(ev_announce_queue_init(&q, &cfg) == EV_STATUS_OK);
    make_item(&a, 1u, 10u, "Payment received");
    assert(ev_announce_queue_push(&q, &a) == EV_STATUS_OK);
    make_item(&a, 2u, 200u, "Refund processed");
    assert(ev_announce_queue_push(&q, &a) == EV_STATUS_OK);

    /* Coalescing updates the existing transaction and reorders it if its
     * priority changes, without creating a duplicate queue entry. */
    make_item(&a, 1u, 250u, "Payment received: updated");
    assert(ev_announce_queue_push(&q, &a) == EV_STATUS_OK);
    assert(ev_announce_queue_size(&q) == 2u);
    assert(ev_announce_queue_pop(&q, &out) == EV_STATUS_OK);
    assert(out.event_key == 1u);
    assert(strcmp(out.text, "Payment received: updated") == 0);
    assert(ev_announce_queue_pop(&q, &out) == EV_STATUS_OK);
    assert(out.event_key == 2u);
    assert(ev_announce_queue_pop(&q, &out) == EV_STATUS_NOT_SUPPORTED);
    return 0;
}
