/*
 * uart_communication.c
 *
 *  Created on: Dec 1, 2026
 *      Author: Admin
 */

#include "uart_communication.h"
#include "command_parser.h"
#include "software_timer.h"
#include <stdio.h>
#include <string.h>

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

#define WAIT_RST 0
#define WAIT_OK 1

static uint8_t comm_state = WAIT_RST;
static uint32_t adc_value = 0;
static char tx_str[32];
static uint32_t counter = 0;

static void update_adc_value(void) {
  HAL_ADC_Start(&hadc1);
  HAL_ADC_PollForConversion(&hadc1, 100);
  adc_value = HAL_ADC_GetValue(&hadc1);
}

static void send_adc_packet(void) {
  update_adc_value();
  int len = snprintf(tx_str, sizeof(tx_str), "!ADC=%lu#\r\n",
                     (unsigned long)adc_value);
  if (len > 0) {
    HAL_UART_Transmit(&huart2, (uint8_t *)tx_str, (uint16_t)len, 100);
  }
}

void uart_communiation_fsm(void) {
  switch (comm_state) {
  case WAIT_RST:
    if (command_flag == 1) {
      command_flag = 0;
      if (command_data == CMD_RST) {
        send_adc_packet();
        counter = 1;
        setTimer(TIMER_TIMEOUT, 3000);
        comm_state = WAIT_OK;
      }
    }
    break;

  case WAIT_OK:
    if (command_flag == 1) {
      command_flag = 0;
      if (command_data == CMD_OK) {
        clearTimer(TIMER_TIMEOUT);
        comm_state = WAIT_RST;
      }
    } else if (timer_flag[TIMER_TIMEOUT] == 1) {
      if (counter < 3) {
        send_adc_packet();
        counter++;
        setTimer(TIMER_TIMEOUT, 3000);
      } else {
        clearTimer(TIMER_TIMEOUT);
        counter = 0;
        comm_state = WAIT_RST;
      }
    }
    break;

  default:
    comm_state = WAIT_RST;
    break;
  }
}
