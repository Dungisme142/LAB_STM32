/*
 * software_timer.h
 *
 *  Created on: Nov 3, 2026
 *      Author: Admin
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

extern int timer_counter[10];
extern int timer_flag[10];

void setTimer(int index, int duration);
void timerRun(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
