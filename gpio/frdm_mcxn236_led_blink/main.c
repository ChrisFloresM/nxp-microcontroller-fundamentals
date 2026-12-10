/*
 * Copyright 2019 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "board.h"
#include "app.h"
#include "pin_mux.h"
#include "peripherals.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*******************************************************************************
 * Variables
******************************************************************************/
uint8_t led_is_on;
uint16_t time_count;

/*******************************************************************************
 * Code
 ******************************************************************************/
/* SysTick_IRQn interrupt handler */
void SYSTICK0_TIMER_REFERENCE_IRQHANDLER(void) {
  	/*  Place your code here */ 
    time_count <<= 1;

    if (led_is_on && time_count >= 0x10)
    {
        GPIO_PortToggle(BOARD_INITPINS_OUTPUT_LED_GPIO, BOARD_INITPINS_OUTPUT_LED_GPIO_PIN_MASK);
        led_is_on = false;
        time_count = 1;
    }

    if (!led_is_on && time_count >= 0x100)
    {
        GPIO_PortToggle(BOARD_INITPINS_OUTPUT_LED_GPIO, BOARD_INITPINS_OUTPUT_LED_GPIO_PIN_MASK);
        led_is_on = true;
        time_count = 1;
    }
}

/*!
 * @brief Main function
 */
int main(void)
{
    /* Board pin init */
    BOARD_InitHardware();

    /* Turn on the led */
    GPIO_PinWrite(BOARD_INITPINS_OUTPUT_LED_GPIO, BOARD_INITPINS_OUTPUT_LED_GPIO_PIN, 1);

    led_is_on = true;
    time_count = 1;

    while (1)
    {
    }
}
