#include "ev_internal.h"

ev_status_t ev_stt_register_backend(const ev_stt_backend_t *backend)
{
    ev_context_t *ctx = ev_get_context();
    if (!ctx->initialized) return EV_STATUS_NOT_INITIALIZED;
    if (backend == NULL || backend->name == NULL ||
        backend->start == NULL || backend->stop == NULL) {
        return EV_STATUS_INVALID_ARGUMENT;
    }
    ctx->stt_backend = *backend;
    ctx->has_stt_backend = true;
    return EV_STATUS_OK;
}

ev_status_t ev_stt_start(uint32_t session_id)
{
    ev_context_t *ctx = ev_get_context();
    if (!ctx->initialized) return EV_STATUS_NOT_INITIALIZED;
    if (!ctx->has_stt_backend) return EV_STATUS_NOT_SUPPORTED;
    return ctx->stt_backend.start(ctx->stt_backend.context, session_id);
}

ev_status_t ev_stt_stop(uint32_t session_id)
{
    ev_context_t *ctx = ev_get_context();
    if (!ctx->initialized) return EV_STATUS_NOT_INITIALIZED;
    if (!ctx->has_stt_backend) return EV_STATUS_NOT_SUPPORTED;
    return ctx->stt_backend.stop(ctx->stt_backend.context, session_id);
}

ev_status_t ev_stt_deliver_text(uint32_t session_id,
                                const char *text,
                                size_t text_length,
                                bool is_final)
{
    ev_context_t *ctx = ev_get_context();
    if (!ctx->initialized) return EV_STATUS_NOT_INITIALIZED;
    if (text == NULL || text_length == 0u) return EV_STATUS_INVALID_ARGUMENT;
    if (ctx->config.text_callback != NULL) {
        ctx->config.text_callback(ctx->config.callback_user_data,
                                  session_id, text, text_length, is_final);
    }
    return EV_STATUS_OK;
}
