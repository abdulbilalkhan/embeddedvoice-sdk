#include "ev_internal.h"
#include "ev_engine.h"

#include <string.h>

static ev_context_t g_ev_context;

ev_context_t *ev_get_context(void)
{
    return &g_ev_context;
}

void ev_log(ev_log_level_t level, const char *message)
{
    if (g_ev_context.config.platform.log != NULL) {
        g_ev_context.config.platform.log(level, message);
    }
}

ev_status_t ev_init(const ev_config_t *config)
{
    if (config == NULL || config->struct_size < sizeof(ev_config_t) ||
        config->version != EV_CONFIG_VERSION) {
        return EV_STATUS_INVALID_ARGUMENT;
    }
    if (g_ev_context.initialized) {
        return EV_STATUS_ALREADY_INITIALIZED;
    }

    memset(&g_ev_context, 0, sizeof(g_ev_context));
    ev_engine_reset();
    g_ev_context.config = *config;
    g_ev_context.initialized = true;
    ev_log(EV_LOG_INFO, "EmbeddedVoice initialized");
    return EV_STATUS_OK;
}

ev_status_t ev_deinit(void)
{
    if (!g_ev_context.initialized) {
        return EV_STATUS_NOT_INITIALIZED;
    }

    ev_engine_reset();
    memset(&g_ev_context, 0, sizeof(g_ev_context));
    return EV_STATUS_OK;
}

bool ev_is_initialized(void)
{
    return g_ev_context.initialized;
}

const char *ev_version_string(void)
{
    return "0.2.0";
}

ev_status_t ev_backend_deliver_event(const ev_event_t *event)
{
    if (!g_ev_context.initialized) return EV_STATUS_NOT_INITIALIZED;
    if (event == NULL) return EV_STATUS_INVALID_ARGUMENT;
    if (g_ev_context.config.event_callback != NULL) {
        g_ev_context.config.event_callback(
            g_ev_context.config.callback_user_data, event);
    }
    return EV_STATUS_OK;
}
