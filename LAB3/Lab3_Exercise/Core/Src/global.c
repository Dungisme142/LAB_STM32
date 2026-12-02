/*
 * global.c
 *
 *  Created on: Nov 3, 2026
 *      Author: Admin
 */

#include "global.h"

int status = INIT;

// Default durations in seconds
int red_duration = 5;
int green_duration = 3;
int amber_duration = 2;

// Display values for 7-segment displays
int time_vertical = 0;
int time_horizontal = 0;
