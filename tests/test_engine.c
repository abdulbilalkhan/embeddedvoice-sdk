#include "ev_engine.h"
#include "ev_sdk.h"

#include <assert.h>
#include <string.h>

static bool online_available = true;
static int offline_context;
static int online_context;
static bool available(void *context) { (void)context; return online_available; }
static ev_status_t speak(void *context, uint32_t id, const char *text, size_t len)
{
    (void)id; (void)text; (void)len;
    return context == &online_context ? EV_STATUS_OK : EV_STATUS_BACKEND_ERROR;
}
static ev_status_t stop(void *context, uint32_t id)
{ (void)context; (void)id; return EV_STATUS_OK; }

int main(void)
{
    ev_config_t config = EV_CONFIG_INIT;
    ev_tts_backend_t offline = {"offline-test", &offline_context, speak, stop};
    ev_tts_backend_t online = {"online-test", &online_context, speak, stop};
    ev_engine_t offline_engine = {
        sizeof(ev_engine_t), EV_ENGINE_ABI_VERSION, "offline", EV_ENGINE_MODE_OFFLINE,
        10u, NULL, NULL, &offline, NULL
    };
    ev_engine_t online_engine = {
        sizeof(ev_engine_t), EV_ENGINE_ABI_VERSION, "online", EV_ENGINE_MODE_ONLINE,
        1u, NULL, available, &online, NULL
    };
    const char *selected = NULL;

    assert(ev_init(&config) == EV_STATUS_OK);
    assert(ev_engine_register(&offline_engine) == EV_STATUS_OK);
    assert(ev_engine_register(&online_engine) == EV_STATUS_OK);
    assert(ev_engine_select_tts(EV_ENGINE_MODE_ONLINE, &selected) == EV_STATUS_OK);
    assert(strcmp(selected, "online") == 0);
    assert(ev_tts_speak(1u, "test", 4u) == EV_STATUS_OK);

    online_available = false;
    assert(ev_engine_select_tts(EV_ENGINE_MODE_ONLINE, &selected) == EV_STATUS_OK);
    assert(strcmp(selected, "offline") == 0);
    assert(ev_tts_speak(1u, "test", 4u) == EV_STATUS_BACKEND_ERROR);

    assert(ev_deinit() == EV_STATUS_OK);
    return 0;
}
