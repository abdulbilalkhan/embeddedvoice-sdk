#ifndef EV_SDK_H
#define EV_SDK_H

#include "ev_backend.h"
#include "ev_config.h"

#ifdef __cplusplus
extern "C" {
#endif

ev_status_t ev_init(const ev_config_t *config);
ev_status_t ev_deinit(void);
bool ev_is_initialized(void);
const char *ev_version_string(void);

ev_status_t ev_tts_register_backend(const ev_tts_backend_t *backend);
ev_status_t ev_tts_speak(uint32_t session_id, const char *text, size_t text_length);
ev_status_t ev_tts_stop(uint32_t session_id);

ev_status_t ev_stt_register_backend(const ev_stt_backend_t *backend);
ev_status_t ev_stt_start(uint32_t session_id);
ev_status_t ev_stt_stop(uint32_t session_id);

/* Called by an STT backend when recognized text is available.
 * The text is borrowed only for the duration of the callback. */
ev_status_t ev_stt_deliver_text(uint32_t session_id,
                                const char *text,
                                size_t text_length,
                                bool is_final);

/* Called by a backend to forward lifecycle/error events to the application. */
ev_status_t ev_backend_deliver_event(const ev_event_t *event);

#ifdef __cplusplus
}
#endif

#endif
