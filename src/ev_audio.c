#include "ev_audio.h"
#include <string.h>
typedef struct { ev_audio_device_t device; bool registered, initialized, started; } ev_audio_slot_t;
static ev_audio_slot_t g_input, g_output;
static ev_audio_slot_t *slot_for(ev_audio_direction_t d) {
    if (d == EV_AUDIO_INPUT) return &g_input;
    if (d == EV_AUDIO_OUTPUT) return &g_output;
    return NULL;
}
static bool valid_format(const ev_audio_format_t *f) {
    return f && f->sample_rate_hz && (f->channels == 1U || f->channels == 2U) &&
           f->sample_format == EV_AUDIO_PCM_S16_LE && f->frames_per_buffer;
}
ev_status_t ev_audio_register(const ev_audio_device_t *d) {
    ev_audio_slot_t *s;
    const ev_audio_driver_ops_t *o;
    if (!d || d->struct_size < sizeof(*d) || d->abi_version != EV_AUDIO_ABI_VERSION ||
        !valid_format(&d->format) || !d->ops) return EV_STATUS_INVALID_ARGUMENT;
    s = slot_for(d->direction); o = d->ops;
    if (!s) return EV_STATUS_INVALID_ARGUMENT;
    if (!o->init || !o->deinit || !o->start || !o->stop ||
        (d->direction == EV_AUDIO_INPUT ? !o->read : !o->write))
        return EV_STATUS_INVALID_ARGUMENT;
    if (s->registered) return EV_STATUS_BUSY;
    memset(s, 0, sizeof(*s)); s->device = *d; s->registered = true;
    return EV_STATUS_OK;
}
ev_status_t ev_audio_unregister(ev_audio_direction_t d) {
    ev_audio_slot_t *s = slot_for(d); ev_status_t r;
    if (!s) return EV_STATUS_INVALID_ARGUMENT;
    if (!s->registered) return EV_STATUS_NOT_INITIALIZED;
    if (s->started) return EV_STATUS_BUSY;
    if (s->initialized) { r=s->device.ops->deinit(s->device.context); if(r!=EV_STATUS_OK)return r; }
    memset(s, 0, sizeof(*s)); return EV_STATUS_OK;
}
ev_status_t ev_audio_start(ev_audio_direction_t d) {
    ev_audio_slot_t *s=slot_for(d); ev_status_t r;
    if(!s)return EV_STATUS_INVALID_ARGUMENT;
    if(!s->registered)return EV_STATUS_NOT_INITIALIZED;
    if(s->started)return EV_STATUS_BUSY;
    if(!s->initialized){r=s->device.ops->init(s->device.context,&s->device.format);if(r!=EV_STATUS_OK)return r;s->initialized=true;}
    r=s->device.ops->start(s->device.context,d);if(r==EV_STATUS_OK)s->started=true;return r;
}
ev_status_t ev_audio_stop(ev_audio_direction_t d) {
    ev_audio_slot_t *s=slot_for(d); ev_status_t r;
    if(!s)return EV_STATUS_INVALID_ARGUMENT;
    if(!s->registered||!s->started)return EV_STATUS_NOT_INITIALIZED;
    r=s->device.ops->stop(s->device.context,d);if(r==EV_STATUS_OK)s->started=false;return r;
}
ev_status_t ev_audio_read(ev_audio_buffer_t *b,uint32_t timeout,size_t *n) {
    if(!b||!b->data||!b->capacity_bytes||!n)return EV_STATUS_INVALID_ARGUMENT;
    if(!g_input.registered||!g_input.started)return EV_STATUS_NOT_INITIALIZED;
    *n=0;return g_input.device.ops->read(g_input.device.context,b,timeout,n);
}
ev_status_t ev_audio_write(const ev_audio_buffer_t *b,uint32_t timeout,size_t *n) {
    if(!b||!b->data||!b->valid_bytes||b->valid_bytes>b->capacity_bytes||!n)
        return EV_STATUS_INVALID_ARGUMENT;
    if(!g_output.registered||!g_output.started)return EV_STATUS_NOT_INITIALIZED;
    *n=0;return g_output.device.ops->write(g_output.device.context,b,timeout,n);
}
bool ev_audio_is_registered(ev_audio_direction_t d) {
    ev_audio_slot_t *s=slot_for(d);return s&&s->registered;
}
