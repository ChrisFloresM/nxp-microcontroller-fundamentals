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
#define BMP280_SLAVE_ADDRESS_SDO_GND 0x76
#define BMP280_SLAVE_ADDRESS_SDO_VCC 0x77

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

    /* 
    I2C Configuration as follows:
        P1_12 ---> Uses FC3_P0 - SDA
        P1_13 ---> Uses FC3_P1 - SCL

        Use LP_FLEXCOMM3_PERIPHERAL
    */

    //Task 1: Read the ID register from the BMP280 device, it must answer with 0x58. Id register address is 0xD0

    uint8_t chip_id = 0;

    lpi2c_master_transfer_t i2c_master_transfer = {
        .flags = kLPI2C_TransferDefaultFlag,
        .slaveAddress = BMP280_SLAVE_ADDRESS_SDO_GND,
        .direction = kLPI2C_Read,
        .subaddress = 0xD0,
        .subaddressSize = 1U,
        .data = &chip_id,
        .dataSize = 1
    };

    status_t status = LPI2C_MasterTransferBlocking(LP_FLEXCOMM3_PERIPHERAL, &i2c_master_transfer);    

    if (status == kStatus_Success)
    {
        LPUART_WriteBlocking(LP_FLEXCOMM4_PERIPHERAL, (uint8_t*)&chip_id, 1);
    }
                             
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
