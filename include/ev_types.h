#ifndef EV_TYPES_H
#define EV_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    EV_STATUS_OK = 0,
    EV_STATUS_INVALID_ARGUMENT,
    EV_STATUS_NOT_INITIALIZED,
    EV_STATUS_ALREADY_INITIALIZED,
    EV_STATUS_NOT_SUPPORTED,
    EV_STATUS_BUSY,
    EV_STATUS_BACKEND_ERROR,
    EV_STATUS_BUFFER_TOO_SMALL
} ev_status_t;

typedef enum {
    EV_EVENT_NONE = 0,
    EV_EVENT_TTS_STARTED,
    EV_EVENT_TTS_COMPLETED,
    EV_EVENT_TTS_ERROR,
    EV_EVENT_STT_STARTED,
    EV_EVENT_STT_PARTIAL_RESULT,
    EV_EVENT_STT_FINAL_RESULT,
    EV_EVENT_STT_STOPPED,
    EV_EVENT_STT_ERROR
} ev_event_type_t;

typedef struct {
    ev_event_type_t type;
    ev_status_t status;
    uint32_t session_id;
} ev_event_t;

typedef void (*ev_event_callback_t)(void *user_data, const ev_event_t *event);
typedef void (*ev_text_callback_t)(void *user_data,
                                   uint32_t session_id,
                                   const char *text,
                                   size_t text_length,
                                   bool is_final);

#ifdef __cplusplus
}
#endif

#endif
