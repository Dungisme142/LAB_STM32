#ifndef SCHEDULER_H
#define SCHEDULER_H
#include "main.h"
#include <stdint.h>

#define SCH_MAX_TASKS 40
#define NO_TASK_ID 0u

void SCH_Init(void);
void SCH_Update(void);         // gọi trong ISR
void SCH_Dispatch_Tasks(void); // gọi trong while(1) của main

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID); // 1 đã xóa; 0 không tìm thấy

uint32_t SCH_Lock(void);
void SCH_Unlock(uint32_t m);

#endif