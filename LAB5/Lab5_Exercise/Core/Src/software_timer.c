/*
 * software_timer.c
 *
 *  Created on: Dec 1, 2026
 *      Author: Admin
 */

#include "software_timer.h"

int timer_flag[MAX_TIMERS] = {0};
static int timer_counter[MAX_TIMERS] = {0};

void setTimer(int index, int duration) {
  if (index < 0 || index >= MAX_TIMERS) {
    return;
  }
  timer_counter[index] = duration / TIMER_CYCLE;
  timer_flag[index] = 0;
}

void clearTimer(int index) {
  if (index < 0 || index >= MAX_TIMERS) {
    return;
  }
  timer_counter[index] = 0;
  timer_flag[index] = 0;
}

void timerRun(void) {
  for (int i = 0; i < MAX_TIMERS; i++) {
    if (timer_counter[i] > 0) {
      timer_counter[i]--;
      if (timer_counter[i] <= 0) {
        timer_flag[i] = 1;
      }
    }
  }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
  if (htim->Instance == TIM2) {
    timerRun();
  }
}
