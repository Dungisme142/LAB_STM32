/*
 * fsm_automatic.c
 *
 *  Created on: Nov 3, 2026
 *      Author: Admin
 */

#include "fsm_automatic.h"
#include "global.h"

void fsm_automatic_run(void) {
  switch (status) {
  case INIT:
    status = AUTO_R_G;
    setTimer(TIMER_COUNTDOWN, 1000);
    time_vertical = red_duration;
    time_horizontal = green_duration;
    show_color(COLOR_RED, COLOR_GREEN);
    break;

  case AUTO_R_G:
    if (isButtonPressed(0)) {
      status = SET_RED;
      break;
    }

    if (isButtonPressed(1)) {
      status = MAN_R_G;
      show_color(COLOR_RED, COLOR_GREEN);
      time_vertical = 0;
      time_horizontal = 0;
      break;
    }

    if (timer_flag[TIMER_COUNTDOWN] == 1) {
      setTimer(TIMER_COUNTDOWN, 1000);
      time_vertical--;
      time_horizontal--;

      if (time_vertical < 0) {
        time_vertical = 0;
      }

      if (time_horizontal < 0) {
        status = AUTO_R_A;
        time_horizontal = amber_duration;
        show_color(COLOR_RED, COLOR_AMBER);
      }
    }
    break;

  case AUTO_R_A:
    if (isButtonPressed(0)) {
      status = SET_RED;
      break;
    }

    if (isButtonPressed(1)) {
      // Ignored and cleared to avoid double trigger into manual mode
    }

    if (timer_flag[TIMER_COUNTDOWN] == 1) {
      setTimer(TIMER_COUNTDOWN, 1000);
      time_vertical--;
      time_horizontal--;

      if (time_vertical < 0) {
        time_vertical = 0;
      }

      if (time_horizontal < 0) {
        status = AUTO_G_R;
        time_vertical = green_duration;
        time_horizontal = red_duration;
        show_color(COLOR_GREEN, COLOR_RED);
      }
    }
    break;

  case AUTO_G_R:
    if (isButtonPressed(0)) {
      status = SET_RED;
      break;
    }

    if (isButtonPressed(1)) {
      status = MAN_G_R;
      show_color(COLOR_GREEN, COLOR_RED);
      time_vertical = 0;
      time_horizontal = 0;
      break;
    }

    if (timer_flag[TIMER_COUNTDOWN] == 1) {
      setTimer(TIMER_COUNTDOWN, 1000);
      time_vertical--;
      time_horizontal--;

      if (time_horizontal < 0) {
        time_horizontal = 0;
      }

      if (time_vertical < 0) {
        status = AUTO_A_R;
        time_vertical = amber_duration;
        show_color(COLOR_AMBER, COLOR_RED);
      }
    }
    break;

  case AUTO_A_R:
    if (isButtonPressed(0)) {
      status = SET_RED;
      break;
    }

    if (isButtonPressed(1)) {
      // Ignored and cleared to avoid double trigger into manual mode
    }

    if (timer_flag[TIMER_COUNTDOWN] == 1) {
      setTimer(TIMER_COUNTDOWN, 1000);
      time_vertical--;
      time_horizontal--;

      if (time_horizontal < 0) {
        time_horizontal = 0;
      }

      if (time_vertical < 0) {
        status = AUTO_R_G;
        time_vertical = red_duration;
        time_horizontal = green_duration;
        show_color(COLOR_RED, COLOR_GREEN);
      }
    }
    break;

  default:
    break;
  }
}
