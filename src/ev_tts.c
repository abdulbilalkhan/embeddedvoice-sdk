#include "ev_internal.h"

ev_status_t ev_tts_register_backend(const ev_tts_backend_t *backend)
{
    ev_context_t *ctx = ev_get_context();
    if (!ctx->initialized) return EV_STATUS_NOT_INITIALIZED;
    if (backend == NULL || backend->name == NULL ||
        backend->speak == NULL || backend->stop == NULL) {
        return EV_STATUS_INVALID_ARGUMENT;
    }
    ctx->tts_backend = *backend;
    ctx->has_tts_backend = true;
    return EV_STATUS_OK;
}

ev_status_t ev_tts_speak(uint32_t session_id, const char *text, size_t text_length)
{
    ev_context_t *ctx = ev_get_context();
    if (!ctx->initialized) return EV_STATUS_NOT_INITIALIZED;
    if (text == NULL || text_length == 0u) return EV_STATUS_INVALID_ARGUMENT;
    if (!ctx->has_tts_backend) return EV_STATUS_NOT_SUPPORTED;
    return ctx->tts_backend.speak(ctx->tts_backend.context,
                                  session_id, text, text_length);
}

ev_status_t ev_tts_stop(uint32_t session_id)
{
    ev_context_t *ctx = ev_get_context();
    if (!ctx->initialized) return EV_STATUS_NOT_INITIALIZED;
    if (!ctx->has_tts_backend) return EV_STATUS_NOT_SUPPORTED;
    return ctx->tts_backend.stop(ctx->tts_backend.context, session_id);
}
