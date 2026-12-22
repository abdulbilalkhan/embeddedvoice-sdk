#ifndef EV_PLATFORM_H
#define EV_PLATFORM_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    EV_LOG_DEBUG = 0,
    EV_LOG_INFO,
    EV_LOG_WARN,
    EV_LOG_ERROR
} ev_log_level_t;

typedef struct {
    void (*log)(ev_log_level_t level, const char *message);
    uint32_t (*get_tick_ms)(void);
} ev_platform_ops_t;

#ifdef __cplusplus
}
#endif

#endif
