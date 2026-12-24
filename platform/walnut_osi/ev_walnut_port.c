#include "ev_walnut_port.h"
#include <string.h>

static ev_walnut_osi_bindings_t g_vendor;
static bool g_bound;

static ev_status_t m_create(void *c, ev_mutex_handle_t *h)
{ (void)c; return g_vendor.mutex_create(g_vendor.vendor_context, h); }
static ev_status_t m_lock(void *c, ev_mutex_handle_t h, uint32_t t)
{ (void)c; return g_vendor.mutex_lock(g_vendor.vendor_context, h, t); }
static void m_unlock(void *c, ev_mutex_handle_t h)
{ (void)c; g_vendor.mutex_unlock(g_vendor.vendor_context, h); }
static void m_delete(void *c, ev_mutex_handle_t h)
{ (void)c; g_vendor.mutex_delete(g_vendor.vendor_context, h); }
static ev_status_t q_create(void *c, uint16_t n, uint16_t s, ev_queue_handle_t *h)
{ (void)c; return g_vendor.queue_create(g_vendor.vendor_context, n, s, h); }
static ev_status_t q_send(void *c, ev_queue_handle_t h, const void *p, uint32_t t)
{ (void)c; return g_vendor.queue_put(g_vendor.vendor_context, h, p, t); }
static ev_status_t q_receive(void *c, ev_queue_handle_t h, void *p, uint32_t t)
{ (void)c; return g_vendor.queue_get(g_vendor.vendor_context, h, p, t); }
static void q_delete(void *c, ev_queue_handle_t h)
{ (void)c; g_vendor.queue_delete(g_vendor.vendor_context, h); }
static ev_status_t t_create(void *c, const char *n, ev_thread_entry_t e, void *a,
                            uint32_t stack, uint8_t prio, ev_thread_handle_t *h)
{ (void)c; return g_vendor.thread_create(g_vendor.vendor_context,n,e,a,stack,prio,h); }
static void t_delete(void *c, ev_thread_handle_t h)
{ (void)c; g_vendor.thread_delete(g_vendor.vendor_context,h); }
static void sleep_ms(void *c, uint32_t ms)
{ (void)c; g_vendor.sleep_ms(g_vendor.vendor_context,ms); }
static uint64_t now_ms(void *c)
{
    uint32_t ticks;
    (void)c;
    ticks = g_vendor.get_ticks(g_vendor.vendor_context);
    return g_vendor.ticks_to_ms(g_vendor.vendor_context, ticks);
}

ev_status_t ev_walnut_osi_install(const ev_walnut_osi_bindings_t *b)
{
    ev_osal_ops_t ops;
    if (b == NULL || b->mutex_create == NULL || b->mutex_lock == NULL ||
        b->mutex_unlock == NULL || b->mutex_delete == NULL ||
        b->queue_create == NULL || b->queue_put == NULL ||
        b->queue_get == NULL || b->queue_delete == NULL ||
        b->thread_create == NULL || b->thread_delete == NULL ||
        b->sleep_ms == NULL || b->ticks_to_ms == NULL || b->get_ticks == NULL)
        return EV_STATUS_INVALID_ARGUMENT;
    if (g_bound) return EV_STATUS_BUSY;
    g_vendor = *b;
    memset(&ops, 0, sizeof(ops));
    ops.struct_size = sizeof(ops);
    ops.abi_version = EV_OSAL_ABI_VERSION;
    ops.mutex_create = m_create; ops.mutex_lock = m_lock;
    ops.mutex_unlock = m_unlock; ops.mutex_destroy = m_delete;
    ops.queue_create = q_create; ops.queue_send = q_send;
    ops.queue_receive = q_receive; ops.queue_destroy = q_delete;
    ops.thread_create = t_create; ops.thread_join_or_delete = t_delete;
    ops.sleep_ms = sleep_ms; ops.monotonic_ms = now_ms;
    if (ev_osal_install(&ops) != EV_STATUS_OK) {
        memset(&g_vendor, 0, sizeof(g_vendor));
        return EV_STATUS_BACKEND_ERROR;
    }
    g_bound = true;
    return EV_STATUS_OK;
}

void ev_walnut_osi_uninstall(void)
{
    if (!g_bound) return;
    ev_osal_reset();
    memset(&g_vendor, 0, sizeof(g_vendor));
    g_bound = false;
}
