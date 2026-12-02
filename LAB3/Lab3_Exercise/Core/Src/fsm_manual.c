/*
 * fsm_manual.c
 *
 *  Created on: Nov 3, 2026
 *      Author: Admin
 */

#include "fsm_manual.h"
#include "global.h"

void fsm_manual_run(void) {
  switch (status) {
  case MAN_R_G:

    if (isButtonPressed(0)) {
      status = SET_RED;
      break;
    }

    if (isButtonPressed(1)) {
      status = MAN_G_R;
      show_color(COLOR_GREEN, COLOR_RED);
      break;
    }

    if (isButtonPressed(2)) {
      status = INIT;
      break;
    }
    break;

  case MAN_G_R:

    if (isButtonPressed(0)) {
      status = SET_RED;
      break;
    }

    if (isButtonPressed(1)) {
      status = MAN_R_G;
      show_color(COLOR_RED, COLOR_GREEN);
      break;
    }

    if (isButtonPressed(2)) {
      status = INIT;
      break;
    }
    break;

  default:
    break;
  }
}
