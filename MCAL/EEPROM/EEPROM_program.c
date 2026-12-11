/*
 * EEPROM_program.c
 *
 *  Created on: Dec 11, 2026
 *      Author: Hamdi
 */

#include "LIB/STD_TYPES.h"
#include "LIB/BIT_MATH.h"

#include "EEPROM_interface.h"
#include "EEPROM_private.h"
#include "EEPROM_config.h"

static uint16 EEPROM_bufferAddress = 0;
static const uint8 *EEPROM_writeBuffer = NULL;
static uint8 *EEPROM_readBuffer = NULL;
static uint16 EEPROM_bufferSize = 0;
static uint16 EEPROM_it = 0;
static void (*EEPROM_noti)(void) = NULL;
static uint8 EEPROM_readWrite = 0; // 1 for read, 2 for write

EEPROM_errorStatus EEPROM_enumWriteByte(uint16 address, uint8 data)
{
    EEPROM_errorStatus status = EEPROM_OK;

    uint32 timer = 0;

    if (address <= EEPROM_MAX_ADDRESS)
    {
        while ((GET_BIT(EECR, EEWE) == 1) && (timer < EEPROM_WAIT_TIME))
        {
            timer++;
        }

        if (timer >= EEPROM_WAIT_TIME)
            status = EEPROM_TIMEOUT;
        else
        {
            // Set address
            EEAR = address;

            // Write data
            EEDR = data;

            __asm__ __volatile__(
                "in r0, 0x3F"
                "\n\t"
                "cli"
                "\n\t"
                "sbi 0x1C, 2"
                "\n\t"
                "sbi 0x1C, 1"
                "\n\t"
                "out 0x3F, r0"
                :
                :
                : "r0", "memory");
        }
    }
    else
        status = EEPROM_INVALID_ADDRESS;

    return status;
}

EEPROM_errorStatus EEPROM_enumReadByte(uint16 address, uint8 *data)
{
    EEPROM_errorStatus status = EEPROM_OK;

    uint32 timer = 0;

    if (data != NULL)
    {
        if (address <= EEPROM_MAX_ADDRESS)
        {
            while ((GET_BIT(EECR, EEWE) == 1) && (timer < EEPROM_WAIT_TIME))
            {
                timer++;
            }

            if (timer >= EEPROM_WAIT_TIME)
                status = EEPROM_TIMEOUT;
            else
            {
                // Set address
                EEAR = address;

                // Enable read
                SET_BIT(EECR, EERE);

                // Read data
                *data = EEDR;
            }
        }
        else
            status = EEPROM_INVALID_ADDRESS;
    }
    else
        status = EEPROM_NULLPTR;

    return status;
}

EEPROM_errorStatus EEPROM_enumWriteBufferSynch(uint16 startAddress, const uint8 *dataBuffer, uint16 bufferSize)
{
    EEPROM_errorStatus status = EEPROM_OK;

    if (dataBuffer != NULL)
    {
        if (((startAddress <= EEPROM_MAX_ADDRESS)) && (bufferSize > 0) && ((startAddress + bufferSize - 1) <= EEPROM_MAX_ADDRESS))
        {
            if (bufferSize <= EEPROM_MAX_SIZE)
            {
                uint16 it = 0;

                while ((it < bufferSize) && (status == EEPROM_OK))
                {
                    status = EEPROM_enumWriteByte((startAddress + it), dataBuffer[it]);
                    it++;
                }
            }
            else
                status = EEPROM_OVERSIZE;
        }
        else
            status = EEPROM_INVALID_ADDRESS;
    }
    else
        status = EEPROM_NULLPTR;

    return status;
}

EEPROM_errorStatus EEPROM_enumReadBufferSynch(uint16 startAddress, uint8 *readData, uint16 bufferSize)
{
    EEPROM_errorStatus status = EEPROM_OK;

    if (readData != NULL)
    {
        if ((startAddress <= EEPROM_MAX_ADDRESS) &&
            (bufferSize > 0) &&
            ((bufferSize - 1) <= (EEPROM_MAX_ADDRESS - startAddress)))
        {
            if (bufferSize <= EEPROM_MAX_SIZE)
            {
                uint16 it = 0;

                while ((it < bufferSize) && (status == EEPROM_OK))
                {
                    status = EEPROM_enumReadByte((startAddress + it), &readData[it]);
                    it++;
                }
            }
            else
                status = EEPROM_OVERSIZE;
        }
        else
            status = EEPROM_INVALID_ADDRESS;
    }
    else
        status = EEPROM_NULLPTR;

    return status;
}

EEPROM_errorStatus EEPROM_enumWriteBufferAsynch(uint16 startAddress, const uint8 *dataBuffer, uint16 bufferSize, void (*notiFunc)(void))
{
    EEPROM_errorStatus status = EEPROM_OK;

    if ((dataBuffer != NULL) && (notiFunc != NULL))
    {
        if ((startAddress <= EEPROM_MAX_ADDRESS) &&
            (bufferSize > 0) &&
            ((bufferSize - 1) <= (EEPROM_MAX_ADDRESS - startAddress)))
        {
            if (bufferSize <= EEPROM_MAX_SIZE)
            {
                EEPROM_bufferAddress = startAddress;

                EEPROM_bufferSize = bufferSize;

                EEPROM_writeBuffer = dataBuffer;

                EEPROM_noti = notiFunc;

                EEPROM_readWrite = 2; // Set to write

                // Enable ready interrupt
                SET_BIT(EECR, EERIE);
            }
            else
                status = EEPROM_OVERSIZE;
        }
        else
            status = EEPROM_INVALID_ADDRESS;
    }
    else
        status = EEPROM_NULLPTR;

    return status;
}

EEPROM_errorStatus EEPROM_enumReadBufferAsynch(uint16 startAddress, uint8 *readData, uint16 bufferSize, void (*notiFunc)(void))
{
    EEPROM_errorStatus status = EEPROM_OK;

    if ((readData != NULL) && (notiFunc != NULL))
    {
        if ((startAddress + bufferSize - 1) <= EEPROM_MAX_ADDRESS)
        {
            if (bufferSize <= EEPROM_MAX_SIZE)
            {
                EEPROM_bufferAddress = startAddress;

                EEPROM_bufferSize = bufferSize;

                EEPROM_readBuffer = readData;

                EEPROM_noti = notiFunc;

                EEPROM_readWrite = 1; // Set to read

                // Enable ready interrupt
                SET_BIT(EECR, EERIE);
            }
            else
                status = EEPROM_OVERSIZE;
        }
        else
            status = EEPROM_INVALID_ADDRESS;
    }
    else
        status = EEPROM_NULLPTR;

    return status;
}

void __vector_17(void) __attribute__((signal));
void __vector_17(void)
{
    EEAR = EEPROM_bufferAddress + EEPROM_it;

    if (EEPROM_it == EEPROM_bufferSize)
    {
        EEPROM_it = 0;

        // Disable ready interrupt
        CLR_BIT(EECR, EERIE);

        if (EEPROM_noti != NULL)
            EEPROM_noti();
    }
    else
    {
        if (EEPROM_readWrite == 2)
        {
            EEDR = EEPROM_writeBuffer[EEPROM_it];

            __asm__ __volatile__(
                "sbi 0x1C, 2"
                "\n\t"
                "sbi 0x1C, 1");
        }
        else if (EEPROM_readWrite == 1)
        {
            // Enable read
            SET_BIT(EECR, EERE);

            EEPROM_readBuffer[EEPROM_it] = EEDR;
        }

        EEPROM_it++;
    }
}
