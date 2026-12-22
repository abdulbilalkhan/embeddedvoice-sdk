#ifndef EV_FREERTOS_PORT_H
#define EV_FREERTOS_PORT_H
/* Include only in FreeRTOS firmware builds; portable core stays RTOS-independent. */
#include <stdint.h>
#include "ev_types.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef void *ev_rtos_queue_t;
typedef void *ev_rtos_mutex_t;
typedef void (*ev_rtos_task_fn)(void *);
ev_status_t ev_freertos_queue_create(uint16_t length,uint16_t item_size,ev_rtos_queue_t *queue);
ev_status_t ev_freertos_queue_send(ev_rtos_queue_t queue,const void *item,uint32_t timeout_ticks);
ev_status_t ev_freertos_queue_receive(ev_rtos_queue_t queue,void *item,uint32_t timeout_ticks);
void ev_freertos_queue_destroy(ev_rtos_queue_t queue);
ev_status_t ev_freertos_mutex_create(ev_rtos_mutex_t *mutex);
ev_status_t ev_freertos_mutex_lock(ev_rtos_mutex_t mutex,uint32_t timeout_ticks);
void ev_freertos_mutex_unlock(ev_rtos_mutex_t mutex);
void ev_freertos_mutex_destroy(ev_rtos_mutex_t mutex);
ev_status_t ev_freertos_task_create(const char *name,ev_rtos_task_fn task,void *argument,uint16_t stack_words,uint8_t priority);
void ev_freertos_delay(uint32_t ticks);
uint32_t ev_freertos_now_ticks(void);
#ifdef __cplusplus
}
#endif
#endif
