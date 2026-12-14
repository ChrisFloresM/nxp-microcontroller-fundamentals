/*
 * Copyright 2019 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "stdio.h"

#include "board.h"
#include "app.h"
#include "pin_mux.h"
#include "peripherals.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define TOGGLE_PERIOD 500U
#define DEBOUNCE_TIME 20U

#define BUFFER_SIZE 25

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
void button_debounce(void);
uint8_t get_size(uint8_t * buffer);

/*******************************************************************************
 * Variables
 ******************************************************************************/
volatile uint32_t tick_count = 0;
uint32_t debounce_start_time = 0;
uint8_t press_event = 0;

/*******************************************************************************
 * Code
 ******************************************************************************/

/*!
 * @brief Main function
 */
int main(void)
{
    char txBuffer[BUFFER_SIZE];

    /* Board pin init */
    BOARD_InitHardware();

    GPIO_PinWrite(BOARD_INITPINS_LED_BLUE_GPIO, BOARD_INITPINS_LED_BLUE_PIN, 0);

    while (1)
    {
        button_debounce();

        if (press_event)
        {
            GPIO_PortToggle(BOARD_INITPINS_LED_BLUE_GPIO, BOARD_INITPINS_LED_BLUE_GPIO_PIN_MASK);
            press_event = 0;
            
            snprintf(txBuffer, sizeof(txBuffer), "Single press detected\r\n");
            LPUART_WriteBlocking(LP_FLEXCOMM4_PERIPHERAL, (uint8_t*)txBuffer, get_size((uint8_t*)txBuffer));
        }
    }

}

uint8_t get_size(uint8_t * buffer)
{
    uint8_t size = 0;
    while(*buffer)
    {
        buffer++;
        size++;
    }

    return size;
}

void SYSTICK0_TIMER_REFERENCE_IRQHANDLER()
{
    tick_count++;
}

void button_debounce()
{
    static uint8_t last_reading = 1;
    uint8_t stable_state = 1;

    volatile uint8_t reading = GPIO_PinRead(BOARD_INITPINS_INPUT_BUTTON_GPIO, BOARD_INITPINS_INPUT_BUTTON_GPIO_PIN);

    //Decide if timer needs to restart
    if (last_reading != reading)
    {
        debounce_start_time = tick_count;
        last_reading = reading;
    }

    //Check for debounce time
    if ((uint32_t)(tick_count - debounce_start_time) >= DEBOUNCE_TIME)
    {
        //Validate that is a new state!
        if (reading != stable_state)
        {
            stable_state = reading;

            //Only when the new stable_state is 0, generate a press event
            if (stable_state == 0)
            {
                press_event = 1;
            }
        }
    }
}