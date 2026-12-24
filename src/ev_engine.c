#include "ev_engine.h"
#include "ev_sdk.h"

#include <string.h>

static ev_engine_t g_engines[EV_ENGINE_MAX_REGISTERED];
static size_t g_engine_count;

void ev_engine_reset(void)
{
    memset(g_engines, 0, sizeof(g_engines));
    g_engine_count = 0u;
}

ev_status_t ev_engine_register(const ev_engine_t *engine)
{
    size_t i;
    if (engine == NULL || engine->struct_size < sizeof(*engine) ||
        engine->abi_version != EV_ENGINE_ABI_VERSION ||
        engine->name == NULL || engine->name[0] == '\0' ||
        (engine->mode != EV_ENGINE_MODE_OFFLINE &&
         engine->mode != EV_ENGINE_MODE_ONLINE) ||
        (engine->tts == NULL && engine->stt == NULL)) {
        return EV_STATUS_INVALID_ARGUMENT;
    }
    if (g_engine_count >= EV_ENGINE_MAX_REGISTERED) return EV_STATUS_BUSY;
    for (i = 0u; i < g_engine_count; ++i) {
        if (strcmp(g_engines[i].name, engine->name) == 0) return EV_STATUS_BUSY;
    }
    g_engines[g_engine_count++] = *engine;
    return EV_STATUS_OK;
}

static const ev_engine_t *find_engine(ev_engine_mode_t preferred,
                                     bool want_tts)
{
    size_t pass, i;
    const ev_engine_t *best;
    for (pass = 0u; pass < 2u; ++pass) {
        ev_engine_mode_t wanted = preferred;
        if (preferred == EV_ENGINE_MODE_ANY) {
            wanted = EV_ENGINE_MODE_ANY;
        } else if (pass == 1u) {
            wanted = preferred == EV_ENGINE_MODE_OFFLINE
                         ? EV_ENGINE_MODE_ONLINE : EV_ENGINE_MODE_OFFLINE;
        }
        best = NULL;
        for (i = 0u; i < g_engine_count; ++i) {
            const ev_engine_t *candidate = &g_engines[i];
            if ((want_tts && candidate->tts == NULL) ||
                (!want_tts && candidate->stt == NULL)) continue;
            if (wanted != EV_ENGINE_MODE_ANY && candidate->mode != wanted) continue;
            if (candidate->is_available != NULL &&
                !candidate->is_available(candidate->context)) continue;
            if (best == NULL || candidate->priority < best->priority) best = candidate;
        }
        if (best != NULL) return best;
        if (preferred == EV_ENGINE_MODE_ANY) break;
    }
    return NULL;
}

ev_status_t ev_engine_select_tts(ev_engine_mode_t preferred_mode,
                                 const char **selected_engine_name)
{
    const ev_engine_t *engine;
    if (!ev_is_initialized()) return EV_STATUS_NOT_INITIALIZED;
    if (preferred_mode < EV_ENGINE_MODE_ANY || preferred_mode > EV_ENGINE_MODE_ONLINE)
        return EV_STATUS_INVALID_ARGUMENT;
    engine = find_engine(preferred_mode, true);
    if (engine == NULL) return EV_STATUS_NOT_SUPPORTED;
    if (selected_engine_name != NULL) *selected_engine_name = engine->name;
    return ev_tts_register_backend(engine->tts);
}

ev_status_t ev_engine_select_stt(ev_engine_mode_t preferred_mode,
                                 const char **selected_engine_name)
{
    const ev_engine_t *engine;
    if (!ev_is_initialized()) return EV_STATUS_NOT_INITIALIZED;
    if (preferred_mode < EV_ENGINE_MODE_ANY || preferred_mode > EV_ENGINE_MODE_ONLINE)
        return EV_STATUS_INVALID_ARGUMENT;
    engine = find_engine(preferred_mode, false);
    if (engine == NULL) return EV_STATUS_NOT_SUPPORTED;
    if (selected_engine_name != NULL) *selected_engine_name = engine->name;
    return ev_stt_register_backend(engine->stt);
}
