#ifndef EV_TRANSPORT_H
#define EV_TRANSPORT_H
#include "ev_types.h"
#ifdef __cplusplus
extern "C" {
#endif
#define EV_TRANSPORT_ABI_VERSION 1u

typedef enum {
    EV_TRANSPORT_DISCONNECTED = 0,
    EV_TRANSPORT_CONNECTING,
    EV_TRANSPORT_CONNECTED,
    EV_TRANSPORT_CLOSING
} ev_transport_state_t;

typedef struct {
    const uint8_t *data;
    size_t length;
    uint64_t timestamp_ms;
    uint32_t sequence;
    uint8_t flags;
} ev_transport_frame_t;

typedef void (*ev_transport_receive_fn)(void *user_data,
                                         const uint8_t *data, size_t length);

typedef struct {
    ev_status_t (*connect)(void *context, const char *url,
                           const char *subprotocol, uint32_t timeout_ms);
    ev_status_t (*send_binary)(void *context, const uint8_t *data,
                               size_t length, uint32_t timeout_ms);
    ev_status_t (*send_text)(void *context, const char *data,
                             size_t length, uint32_t timeout_ms);
    ev_status_t (*set_receiver)(void *context,
                                ev_transport_receive_fn receiver,
                                void *user_data);
    ev_status_t (*ping)(void *context, const uint8_t *payload, size_t length);
    void (*close)(void *context);
} ev_transport_ops_t;

typedef struct {
    uint32_t struct_size;
    uint32_t abi_version;
    const ev_transport_ops_t *ops;
    void *context;
} ev_transport_t;

#ifdef __cplusplus
}
#endif
#endif
