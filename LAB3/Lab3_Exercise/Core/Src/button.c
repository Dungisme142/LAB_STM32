/*
 * button.c
 *
 *  Created on: Nov 3, 2026
 *      Author: Admin
 */

#include "global.h"
#include "button.h"

static uint16_t button_pins[NUM_BUTTONS] = {GPIO_PIN_0, GPIO_PIN_1, GPIO_PIN_2};

static int KeyReg0[NUM_BUTTONS] = {GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET};
static int KeyReg1[NUM_BUTTONS] = {GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET};
static int KeyReg2[NUM_BUTTONS] = {GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET};
static int KeyReg3[NUM_BUTTONS] = {GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET};

static int button_flag[NUM_BUTTONS] = {0, 0, 0};
static int TimeOutForKeyPress[NUM_BUTTONS] = {100, 100, 100};

void getKeyInput(void) {
    for (int i = 0; i < NUM_BUTTONS; i++) {
        KeyReg2[i] = KeyReg1[i];
        KeyReg1[i] = KeyReg0[i];
        KeyReg0[i] = HAL_GPIO_ReadPin(GPIOB, button_pins[i]);

        if ((KeyReg1[i] == KeyReg0[i]) && (KeyReg1[i] == KeyReg2[i])) {
            if (KeyReg2[i] != KeyReg3[i]) {
                KeyReg3[i] = KeyReg2[i];
                if (KeyReg2[i] == GPIO_PIN_RESET) {
                    button_flag[i] = 1;
                    TimeOutForKeyPress[i] = 100; // 1 second (100 * 10ms)
                }
            } else {
                if (KeyReg2[i] == GPIO_PIN_RESET) {
                    // Auto-repeat when holding down Button 2 (Increase, index 1)
                    if (i == 1) {
                        TimeOutForKeyPress[i]--;
                        if (TimeOutForKeyPress[i] <= 0) {
                            TimeOutForKeyPress[i] = 20; // 200ms
                            button_flag[i] = 1;
                        }
                    }
                }
            }
        }
    }
}

void button_reading(void) {
    getKeyInput();
}

int isButtonPressed(int index) {
    if (index >= 0 && index < NUM_BUTTONS) {
        if (button_flag[index] == 1) {
            button_flag[index] = 0;
            return 1;
        }
    }
    return 0;
}
