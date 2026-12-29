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
size_t get_buffer_size(uint8_t * buffer);

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Code
 ******************************************************************************/

/*!
 * @brief Main function
 */
int main(void)
{
    /* Board pin init */
    BOARD_InitHardware();

    char buffer[100] = "Hello, world!\n\r";

    LPUART_WriteBlocking(LP_FLEXCOMM4_PERIPHERAL, (const uint8_t*)buffer, get_buffer_size((uint8_t*)buffer));

    while (1)
    {
    }
}

size_t get_buffer_size(uint8_t * buffer)
{
    size_t count = 0;

    while(*buffer)
    {
        count++;
        buffer++;
    }

    return count;
}
