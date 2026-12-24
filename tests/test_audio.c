#include "ev_audio.h"

#include <assert.h>
#include <string.h>

typedef struct { unsigned init, start, stop, deinit; } fake_t;
static ev_status_t init(void *p, const ev_audio_format_t *f)
{ fake_t *s=p; assert(f->sample_rate_hz==16000u); s->init++; return EV_STATUS_OK; }
static ev_status_t deinit(void *p) { ((fake_t *)p)->deinit++; return EV_STATUS_OK; }
static ev_status_t start(void *p, ev_audio_direction_t d)
{ (void)d; ((fake_t *)p)->start++; return EV_STATUS_OK; }
static ev_status_t stop(void *p, ev_audio_direction_t d)
{ (void)d; ((fake_t *)p)->stop++; return EV_STATUS_OK; }
static ev_status_t read_audio(void *p, ev_audio_buffer_t *b, uint32_t t, size_t *n)
{ (void)p; (void)t; *n=b->capacity_bytes; b->valid_bytes=*n; return EV_STATUS_OK; }
static ev_status_t write_audio(void *p, const ev_audio_buffer_t *b, uint32_t t, size_t *n)
{ (void)p; (void)t; *n=b->valid_bytes; return EV_STATUS_OK; }

int main(void)
{
    fake_t input={0}, output={0};
    const ev_audio_driver_ops_t in_ops={init,deinit,start,stop,read_audio,NULL};
    const ev_audio_driver_ops_t out_ops={init,deinit,start,stop,NULL,write_audio};
    ev_audio_format_t format={16000u,1u,EV_AUDIO_PCM_S16_LE,160u};
    ev_audio_device_t in={sizeof(ev_audio_device_t),EV_AUDIO_ABI_VERSION,EV_AUDIO_INPUT,format,&in_ops,&input};
    ev_audio_device_t out={sizeof(ev_audio_device_t),EV_AUDIO_ABI_VERSION,EV_AUDIO_OUTPUT,format,&out_ops,&output};
    unsigned char data[320];
    ev_audio_buffer_t buffer={data,sizeof(data),sizeof(data),0u};
    size_t transferred=0u;

    assert(ev_audio_register(&in)==EV_STATUS_OK);
    assert(ev_audio_register(&out)==EV_STATUS_OK);
    assert(ev_audio_start(EV_AUDIO_INPUT)==EV_STATUS_OK);
    assert(ev_audio_start(EV_AUDIO_OUTPUT)==EV_STATUS_OK);
    assert(ev_audio_read(&buffer,10u,&transferred)==EV_STATUS_OK);
    assert(transferred==sizeof(data));
    assert(ev_audio_write(&buffer,10u,&transferred)==EV_STATUS_OK);
    assert(transferred==sizeof(data));
    assert(ev_audio_stop(EV_AUDIO_INPUT)==EV_STATUS_OK);
    assert(ev_audio_stop(EV_AUDIO_OUTPUT)==EV_STATUS_OK);
    assert(ev_audio_unregister(EV_AUDIO_INPUT)==EV_STATUS_OK);
    assert(ev_audio_unregister(EV_AUDIO_OUTPUT)==EV_STATUS_OK);
    assert(input.init==1u && input.deinit==1u && input.start==1u && input.stop==1u);
    assert(output.init==1u && output.deinit==1u && output.start==1u && output.stop==1u);
    return 0;
}
