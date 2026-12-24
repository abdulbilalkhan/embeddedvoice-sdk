#include "ev_osal.h"
#include <string.h>

static ev_osal_ops_t g_ops;
static bool g_installed;

ev_status_t ev_osal_install(const ev_osal_ops_t *ops)
{
    if (ops == NULL || ops->struct_size < sizeof(*ops) ||
        ops->abi_version != EV_OSAL_ABI_VERSION ||
        ops->mutex_create == NULL || ops->mutex_lock == NULL ||
        ops->mutex_unlock == NULL || ops->mutex_destroy == NULL ||
        ops->queue_create == NULL || ops->queue_send == NULL ||
        ops->queue_receive == NULL || ops->queue_destroy == NULL ||
        ops->thread_create == NULL || ops->thread_join_or_delete == NULL ||
        ops->sleep_ms == NULL || ops->monotonic_ms == NULL) {
        return EV_STATUS_INVALID_ARGUMENT;
    }
    if (g_installed) return EV_STATUS_BUSY;
    g_ops = *ops;
    g_installed = true;
    return EV_STATUS_OK;
}

const ev_osal_ops_t *ev_osal_get(void)
{
    return g_installed ? &g_ops : NULL;
}

void ev_osal_reset(void)
{
    memset(&g_ops, 0, sizeof(g_ops));
    g_installed = false;
}
