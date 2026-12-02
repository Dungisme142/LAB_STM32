/*
 * fsm_setting.c
 *
 *  Created on: Nov 3, 2026
 *      Author: Admin
 */

#include "fsm_setting.h"
#include "global.h"

static int temp_count = 0;
static int blink_state = 0;
static int current_mode = 0;

void fsm_setting_run(void) {
  switch (status) {
  case SET_RED:
    if (current_mode != SET_RED) {
      current_mode = SET_RED;
      temp_count = red_duration;
      time_vertical = 2;
      time_horizontal = temp_count;
      blink_state = 1;
      setTimer(TIMER_BLINK, 250);
      show_color(COLOR_RED, COLOR_RED);
    }

    if (isButtonPressed(0)) {
      status = SET_GREEN;
      break;
    }

    if (timer_flag[TIMER_BLINK] == 1) {
      setTimer(TIMER_BLINK, 250);
      blink_state = !blink_state;
      if (blink_state) {
        show_color(COLOR_RED, COLOR_RED);
      } else {
        show_color(0, 0);
      }
    }

    if (isButtonPressed(1)) {
      temp_count++;
      if (temp_count > 99) {
        temp_count = 1;
      }
      time_horizontal = temp_count;
    }

    if (isButtonPressed(2)) {
      red_duration = temp_count;
    }
    break;

  case SET_GREEN:
    if (current_mode != SET_GREEN) {
      current_mode = SET_GREEN;
      temp_count = green_duration;
      time_vertical = 3;
      time_horizontal = temp_count;
      blink_state = 1;
      setTimer(TIMER_BLINK, 250);
      show_color(COLOR_GREEN, COLOR_GREEN);
    }

    if (isButtonPressed(0)) {
      status = SET_AMBER;
      break;
    }

    if (timer_flag[TIMER_BLINK] == 1) {
      setTimer(TIMER_BLINK, 250);
      blink_state = !blink_state;
      if (blink_state) {
        show_color(COLOR_GREEN, COLOR_GREEN);
      } else {
        show_color(0, 0);
      }
    }

    if (isButtonPressed(1)) {
      temp_count++;
      if (temp_count > 99) {
        temp_count = 1;
      }
      time_horizontal = temp_count;
    }

    if (isButtonPressed(2)) {
      green_duration = temp_count;
    }
    break;

  case SET_AMBER:
    if (current_mode != SET_AMBER) {
      current_mode = SET_AMBER;
      temp_count = amber_duration;
      time_vertical = 4;
      time_horizontal = temp_count;
      blink_state = 1;
      setTimer(TIMER_BLINK, 250);
      show_color(COLOR_AMBER, COLOR_AMBER);
    }

    if (isButtonPressed(0)) {
      status = INIT;
      current_mode = 0;
      break;
    }

    if (timer_flag[TIMER_BLINK] == 1) {
      setTimer(TIMER_BLINK, 250);
      blink_state = !blink_state;
      if (blink_state) {
        show_color(COLOR_AMBER, COLOR_AMBER);
      } else {
        show_color(0, 0);
      }
    }

    if (isButtonPressed(1)) {
      temp_count++;
      if (temp_count > 99) {
        temp_count = 1;
      }
      time_horizontal = temp_count;
    }

    if (isButtonPressed(2)) {
      amber_duration = temp_count;
    }
    break;

  default:
    current_mode = 0;
    break;
  }
}
