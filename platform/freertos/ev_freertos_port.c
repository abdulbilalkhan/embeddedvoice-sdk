#include "ev_freertos_port.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"
ev_status_t ev_freertos_queue_create(uint16_t n,uint16_t size,ev_rtos_queue_t *q){
 if(!n||!size||!q)return EV_STATUS_INVALID_ARGUMENT;
 *q=(void *)xQueueCreate(n,size);return *q?EV_STATUS_OK:EV_STATUS_BACKEND_ERROR;}
ev_status_t ev_freertos_queue_send(ev_rtos_queue_t q,const void *p,uint32_t t){
 if(!q||!p)return EV_STATUS_INVALID_ARGUMENT;
 return xQueueSend((QueueHandle_t)q,p,(TickType_t)t)==pdPASS?EV_STATUS_OK:EV_STATUS_BUSY;}
ev_status_t ev_freertos_queue_receive(ev_rtos_queue_t q,void *p,uint32_t t){
 if(!q||!p)return EV_STATUS_INVALID_ARGUMENT;
 return xQueueReceive((QueueHandle_t)q,p,(TickType_t)t)==pdPASS?EV_STATUS_OK:EV_STATUS_BUSY;}
void ev_freertos_queue_destroy(ev_rtos_queue_t q){if(q)vQueueDelete((QueueHandle_t)q);}
ev_status_t ev_freertos_mutex_create(ev_rtos_mutex_t *m){
 if(!m)return EV_STATUS_INVALID_ARGUMENT;*m=(void *)xSemaphoreCreateMutex();
 return *m?EV_STATUS_OK:EV_STATUS_BACKEND_ERROR;}
ev_status_t ev_freertos_mutex_lock(ev_rtos_mutex_t m,uint32_t t){
 if(!m)return EV_STATUS_INVALID_ARGUMENT;
 return xSemaphoreTake((SemaphoreHandle_t)m,(TickType_t)t)==pdPASS?EV_STATUS_OK:EV_STATUS_BUSY;}
void ev_freertos_mutex_unlock(ev_rtos_mutex_t m){if(m)(void)xSemaphoreGive((SemaphoreHandle_t)m);}
void ev_freertos_mutex_destroy(ev_rtos_mutex_t m){if(m)vSemaphoreDelete((SemaphoreHandle_t)m);}
ev_status_t ev_freertos_task_create(const char *name,ev_rtos_task_fn fn,void *arg,uint16_t stack,uint8_t prio){
 if(!fn||!stack)return EV_STATUS_INVALID_ARGUMENT;
 return xTaskCreate((TaskFunction_t)fn,name?name:"ev_task",(configSTACK_DEPTH_TYPE)stack,arg,
                    (UBaseType_t)prio,NULL)==pdPASS?EV_STATUS_OK:EV_STATUS_BACKEND_ERROR;}
void ev_freertos_delay(uint32_t t){vTaskDelay((TickType_t)t);}
uint32_t ev_freertos_now_ticks(void){return (uint32_t)xTaskGetTickCount();}
