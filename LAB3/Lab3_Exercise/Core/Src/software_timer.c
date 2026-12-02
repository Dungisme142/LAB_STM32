/*
 * software_timer.c
 *
 *  Created on: Nov 3, 2026
 *      Author: Admin
 */

#include "global.h"
#include "software_timer.h"

int timer_counter[10] = {0};
int timer_flag[10] = {0};

void setTimer(int index, int duration) {
    if (index >= 0 && index < 10) {
        timer_counter[index] = duration / TICK_MS;
        timer_flag[index] = 0;
    }
}

void timerRun(void) {
    for (int i = 0; i < 10; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] <= 0) {
                timer_flag[i] = 1;
            }
        }
    }
}
