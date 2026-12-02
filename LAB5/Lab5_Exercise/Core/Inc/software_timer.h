/*
 * software_timer.h
 *
 *  Created on: Dec 1, 2026
 *      Author: Admin
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include "main.h"

#define TIMER_CYCLE   10  /* TIM2 interrupt period: (7999+1)*(9+1)/8MHz = 10ms */
#define MAX_TIMERS    4

#define TIMER_TIMEOUT 0
#define TIMER_LED     1

extern int timer_flag[MAX_TIMERS];

void setTimer(int index, int duration);
void clearTimer(int index);
void timerRun(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
