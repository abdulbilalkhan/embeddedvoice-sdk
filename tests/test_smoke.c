#include "ev_sdk.h"

#include <assert.h>
#include <stdio.h>

int main(void)
{
    ev_config_t config = EV_CONFIG_INIT;

    assert(ev_is_initialized() == false);
    assert(ev_init(&config) == EV_STATUS_OK);
    assert(ev_is_initialized() == true);
    assert(ev_init(&config) == EV_STATUS_ALREADY_INITIALIZED);
    assert(ev_deinit() == EV_STATUS_OK);
    assert(ev_is_initialized() == false);

    puts("EmbeddedVoice smoke test passed");
    return 0;
}
