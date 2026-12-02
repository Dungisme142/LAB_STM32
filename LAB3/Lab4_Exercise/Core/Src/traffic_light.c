/*
 * traffic_light.c
 *
 *  Created on: Nov 3, 2026
 *      Author: Admin
 */

#include "traffic_light.h"
#include "global.h"

// Common Anode 7-segment segment table (A-G mapped to PB5-PB11)
// 0: Segment ON (GPIO_PIN_RESET), 1: Segment OFF (GPIO_PIN_SET)
static const uint8_t seg_code[10] = {
    0x40, // 0: 0100 0000 (g=1, a..f=0)
    0x79, // 1: 0111 1001 (b,c=0, others=1)
    0x24, // 2: 0010 0100 (c,f=1, others=0)
    0x30, // 3: 0011 0000 (e,f=1, others=0)
    0x19, // 4: 0001 1001 (a,d,e=1, others=0)
    0x12, // 5: 0001 0010 (b,e=1, others=0)
    0x02, // 6: 0000 0010 (b=1, others=0)
    0x78, // 7: 0111 1000 (d,e,f,g=1, others=0)
    0x00, // 8: 0000 0000 (all 0)
    0x10  // 9: 0001 0000 (e=1, others=0)
};

void show_color(int vertical_color, int horizontal_color) {
  // Vertical lane: PA0 (Red), PA1 (Amber), PA2 (Green)
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2,
                    GPIO_PIN_RESET);
  if (vertical_color == COLOR_RED) {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET);
  } else if (vertical_color == COLOR_AMBER) {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
  } else if (vertical_color == COLOR_GREEN) {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET);
  }

  // Horizontal lane: PA3 (Red), PA4 (Amber), PA5 (Green)
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5,
                    GPIO_PIN_RESET);
  if (horizontal_color == COLOR_RED) {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET);
  } else if (horizontal_color == COLOR_AMBER) {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
  } else if (horizontal_color == COLOR_GREEN) {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
  }
}

void display7SEG(int num) {
  if (num < 0 || num > 9) {
    // Turn off all segments
    HAL_GPIO_WritePin(GPIOB,
                      GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 |
                          GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11,
                      GPIO_PIN_SET);
    return;
  }

  uint8_t code = seg_code[num];
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5,
                    (code & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6,
                    (code & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7,
                    (code & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8,
                    (code & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9,
                    (code & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10,
                    (code & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11,
                    (code & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void update7SEG(int index) {
  // Turn off all digits before switching to prevent ghosting (SET = 3.3V cuts off PNP)
  HAL_GPIO_WritePin(GPIOA,
                    GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11,
                    GPIO_PIN_SET);

  switch (index) {
  case 0: // PA8: Vertical tens (RESET = 0V turns ON PNP)
    display7SEG(time_vertical / 10);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
    break;
  case 1: // PA9: Vertical units
    display7SEG(time_vertical % 10);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_RESET);
    break;
  case 2: // PA10: Horizontal tens
    display7SEG(time_horizontal / 10);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_RESET);
    break;
  case 3: // PA11: Horizontal units
    display7SEG(time_horizontal % 10);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
    break;
  default:
    break;
  }
}

void scan7SEG(void) {
  static int scan_index = 0;

  // Initialize timer on first run if not yet started
  if (timer_counter[TIMER_7SEG] == 0 && timer_flag[TIMER_7SEG] == 0) {
    timer_flag[TIMER_7SEG] = 1;
  }

  if (timer_flag[TIMER_7SEG] == 1) {
    setTimer(TIMER_7SEG,
             250); // 250ms scan time per digit (1000ms total period)
    update7SEG(scan_index);
    scan_index++;
    if (scan_index >= 4) {
      scan_index = 0;
    }
  }
}
