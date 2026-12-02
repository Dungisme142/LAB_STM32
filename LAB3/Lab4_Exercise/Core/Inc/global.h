/*
 * global.h
 *
 *  Created on: Nov 3, 2026
 *      Author: Admin
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_setting.h"

#define TICK_MS 10

// States for Auto Mode
#define INIT        10
#define AUTO_R_G    11
#define AUTO_R_A    12
#define AUTO_G_R    13
#define AUTO_A_R    14

// States for Manual Mode
#define MAN_R_G     21
#define MAN_G_R     22

// States for Setting Mode
#define SET_RED     31
#define SET_AMBER   32
#define SET_GREEN   33

// Color Macros
#define COLOR_GREEN 1
#define COLOR_RED   2
#define COLOR_AMBER 3

// Software Timer Indices
#define TIMER_AUTO       0
#define TIMER_BLINK      1
#define TIMER_7SEG       2
#define TIMER_COUNTDOWN  3

// Shared variables
extern int status;
extern int red_duration;
extern int green_duration;
extern int amber_duration;
extern int time_vertical;
extern int time_horizontal;

#endif /* INC_GLOBAL_H_ */
