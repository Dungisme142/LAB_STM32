/*
 * command_parser.c
 *
 *  Created on: Dec 1, 2026
 *      Author: Admin
 */

#include "command_parser.h"
#include <string.h>

#define PARSER_IDLE 0
#define PARSER_RECEIVING 1
#define MAX_CMD_LEN 10

uint8_t temp = 0;
uint8_t buffer[MAX_BUFFER_SIZE] = {0};
uint8_t index_buffer = 0;
uint8_t buffer_flag = 0;

uint8_t command_flag = 0;
uint8_t command_data = CMD_NONE;

static uint8_t read_index = 0;
static uint8_t parser_state = PARSER_IDLE;
static char cmd_buf[MAX_CMD_LEN];
static uint8_t cmd_len = 0;

void command_parser_fsm(void) {
  while (read_index != index_buffer) {
    uint8_t ch = buffer[read_index];
    read_index++;
    if (read_index >= MAX_BUFFER_SIZE) {
      read_index = 0;
    }

    switch (parser_state) {
    case PARSER_IDLE:
      if (ch == '!') {
        parser_state = PARSER_RECEIVING;
        cmd_len = 0;
        continue;
      }
      break;

    case PARSER_RECEIVING:
      if (ch == '#') {
        cmd_buf[cmd_len] = '\0';
        if (strcmp(cmd_buf, "RST") == 0) {
          command_flag = 1;
          command_data = CMD_RST;
        } else if (strcmp(cmd_buf, "OK") == 0) {
          command_flag = 1;
          command_data = CMD_OK;
        }
        parser_state = PARSER_IDLE;
        cmd_len = 0;
      } else if (ch == '!') {
        parser_state = PARSER_RECEIVING;
        cmd_len = 0;
        continue;
      } else {
        if (cmd_len < MAX_CMD_LEN - 1) {
          cmd_buf[cmd_len++] = (char)ch;
        } else {
          parser_state = PARSER_IDLE;
          cmd_len = 0;
        }
      }
      break;

    default:
      parser_state = PARSER_IDLE;
      cmd_len = 0;
      break;
    }
  }
}
