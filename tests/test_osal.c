#include "ev_osal.h"
#include <assert.h>
#include <string.h>

static ev_status_t mc(void *c, ev_mutex_handle_t *h){(void)c;*h=(void *)1;return EV_STATUS_OK;}
static ev_status_t ml(void *c,ev_mutex_handle_t h,uint32_t t){(void)c;(void)h;(void)t;return EV_STATUS_OK;}
static void mu(void *c,ev_mutex_handle_t h){(void)c;(void)h;}
static void md(void *c,ev_mutex_handle_t h){(void)c;(void)h;}
static ev_status_t qc(void *c,uint16_t n,uint16_t s,ev_queue_handle_t *h){(void)c;(void)n;(void)s;*h=(void *)2;return EV_STATUS_OK;}
static ev_status_t qs(void *c,ev_queue_handle_t h,const void *p,uint32_t t){(void)c;(void)h;(void)p;(void)t;return EV_STATUS_OK;}
static ev_status_t qr(void *c,ev_queue_handle_t h,void *p,uint32_t t){(void)c;(void)h;(void)p;(void)t;return EV_STATUS_OK;}
static void qd(void *c,ev_queue_handle_t h){(void)c;(void)h;}
static ev_status_t tc(void *c,const char *n,ev_thread_entry_t e,void *a,uint32_t s,uint8_t p,ev_thread_handle_t *h){(void)c;(void)n;(void)e;(void)a;(void)s;(void)p;*h=(void *)3;return EV_STATUS_OK;}
static void td(void *c,ev_thread_handle_t h){(void)c;(void)h;}
static void sl(void *c,uint32_t ms){(void)c;(void)ms;}
static uint64_t now(void *c){(void)c;return 42u;}

int main(void)
{
    ev_osal_ops_t ops;
    memset(&ops,0,sizeof(ops));
    ops.struct_size=sizeof(ops); ops.abi_version=EV_OSAL_ABI_VERSION;
    ops.mutex_create=mc; ops.mutex_lock=ml; ops.mutex_unlock=mu; ops.mutex_destroy=md;
    ops.queue_create=qc; ops.queue_send=qs; ops.queue_receive=qr; ops.queue_destroy=qd;
    ops.thread_create=tc; ops.thread_join_or_delete=td; ops.sleep_ms=sl; ops.monotonic_ms=now;
    assert(ev_osal_get()==0);
    assert(ev_osal_install(&ops)==EV_STATUS_OK);
    assert(ev_osal_get()!=0 && ev_osal_get()->monotonic_ms(0)==42u);
    assert(ev_osal_install(&ops)==EV_STATUS_BUSY);
    ev_osal_reset();
    assert(ev_osal_get()==0);
    return 0;
}
