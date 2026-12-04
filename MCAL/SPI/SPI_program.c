/*
 * SPI_program.c
 *
 *  Created on: Dec 4, 2026
 *      Author: Hamdi
 */

#include "LIB/STD_TYPES.h"
#include "LIB/BIT_MATH.h"

#include "SPI_interface.h"
#include "SPI_private.h"
#include "SPI_config.h"

static volatile uint8 SPI_status = IDLE;
static uint32 SPI_index = 0;
static uint8 *DataToSendBuffer = NULL;
static uint8 *DataToReceiveBuffer = NULL;
static uint32 SPI_bufferSize = 0;
static void (*notification)(void) = NULL;

void SPI_voidInit(void)
{
    // Disable SPI interrupt initially
    CLR_BIT(SPCR, SPIE);

    // configure SPI data order
    #if SPI_DATA_ORDER == SPI_LSB_FIRST
        SET_BIT(SPCR, DORD);
    #elif SPI_DATA_ORDER == SPI_MSB_FIRST
        CLR_BIT(SPCR, DORD);
    #else
        #error "INVALID SPI_DATA_ORDER CONFIGURATION"
    #endif

    // configure SPI mode
    #if SPI_MODE == SPI_MASTER
        SET_BIT(SPCR, MSTR);
    #elif SPI_MODE == SPI_SLAVE
        CLR_BIT(SPCR, MSTR);
    #else
        #error "INVALID SPI_MODE CONFIGURATION"
    #endif

    // configure SPI clock polarity
    #if SPI_CLOCK_POLARITY == SPI_LEADING_EDGE_RISING
        CLR_BIT(SPCR, CPOL);
    #elif SPI_CLOCK_POLARITY == SPI_LEADING_EDGE_FALLING
        SET_BIT(SPCR, CPOL);
    #else
        #error "INVALID SPI_CLOCK_POLARITY CONFIGURATION"
    #endif

    // configure SPI clock phase
    #if SPI_CLOCK_PHASE == SPI_SAMPLE_LEADING_EDGE
        CLR_BIT(SPCR, CPHA);
    #elif SPI_CLOCK_PHASE == SPI_SETUP_LEADING_EDGE
        SET_BIT(SPCR, CPHA);
    #else
        #error "INVALID SPI_CLOCK_PHASE CONFIGURATION"
    #endif

    // configure SPI clock frequency
    #if SPI_CLOCK_FREQUENCY == SPI_CLOCK_DIV_4
        CLR_BIT(SPCR, SPR1);
        CLR_BIT(SPCR, SPR0);
        CLR_BIT(SPSR, SPI2X);
    #elif SPI_CLOCK_FREQUENCY == SPI_CLOCK_DIV_16
        SET_BIT(SPCR, SPR0);
        CLR_BIT(SPCR, SPR1);
        CLR_BIT(SPSR, SPI2X);
    #elif SPI_CLOCK_FREQUENCY == SPI_CLOCK_DIV_64
        CLR_BIT(SPCR, SPR0);
        SET_BIT(SPCR, SPR1);
        CLR_BIT(SPSR, SPI2X);
    #elif SPI_CLOCK_FREQUENCY == SPI_CLOCK_DIV_128
        SET_BIT(SPCR, SPR0);
        SET_BIT(SPCR, SPR1);
        CLR_BIT(SPSR, SPI2X);
    #elif SPI_CLOCK_FREQUENCY == SPI_CLOCK_DIV_2
        CLR_BIT(SPCR, SPR1);
        CLR_BIT(SPCR, SPR0);
        SET_BIT(SPSR, SPI2X);
    #elif SPI_CLOCK_FREQUENCY == SPI_CLOCK_DIV_8
        SET_BIT(SPCR, SPR0);
        CLR_BIT(SPCR, SPR1);
        SET_BIT(SPSR, SPI2X);
    #elif SPI_CLOCK_FREQUENCY == SPI_CLOCK_DIV_32
        CLR_BIT(SPCR, SPR0);
        SET_BIT(SPCR, SPR1);
        SET_BIT(SPSR, SPI2X);
    #else
        #error "INVALID SPI_CLOCK_FREQUENCY CONFIGURATION"
    #endif

    // configure SPI enable
    #if SPI_ENABLE == ENABLE
        SET_BIT(SPCR, SPE);
    #elif SPI_ENABLE == DISABLE
        CLR_BIT(SPCR, SPE);
    #else
        #error "INVALID SPI_ENABLE CONFIGURATION"
    #endif
}

SPI_errorStatus SPI_enumSendReceive(uint8 DataToSend, uint8 *DataToReceive)
{
    SPI_errorStatus status = SPI_OK;
    uint32 timer = 0;

    if (DataToReceive != NULL)
    {
        if (SPI_status == IDLE)
        {
            SPI_status = BUSY;

            SPDR = DataToSend;

            while (((GET_BIT(SPSR, SPIF)) == 0) && (timer < SPI_TIMEOUT_VALUE))
                timer++;

            if (timer == SPI_TIMEOUT_VALUE)
                status = SPI_TIMEOUT;
            else
                *DataToReceive = SPDR;
            
            SPI_status = IDLE;
        }
        else
            status = SPI_BUSY;
    }
    else
        status = SPI_NULLPTR;

    return status;
}

SPI_errorStatus SPI_enumBufferTransceiveSynch(uint8 *DataToSend, uint8 *DataToReceive, uint32 bufferSize)
{
    SPI_errorStatus status = SPI_OK;

    if ((DataToSend != NULL) && (DataToReceive != NULL))
    {
        uint32 counter = 0;
        while (counter < bufferSize)
        {
            status = SPI_enumSendReceive(DataToSend[counter], &DataToReceive[counter]);
            
            if (status == SPI_OK)  
                counter++;
            else
                break;
        }
    }
    else
        status = SPI_NULLPTR;
    
    return status;
}

SPI_errorStatus SPI_enumBufferTransceiveAsynch(uint8 *DataToSend, uint8 *DataToReceive, uint32 bufferSize, void (*callback)(void))
{
    SPI_errorStatus status = SPI_OK;

    if ((DataToSend != NULL) && (DataToReceive != NULL) && (callback != NULL))
    {
        if (SPI_status == IDLE)
        {
            SPI_status = BUSY;

            if (bufferSize == 0)
            {
                status = SPI_INVALID_BUFFER_SIZE;
                SPI_status = IDLE;
            }
            else
            {
                SPI_bufferSize = bufferSize;
                DataToSendBuffer = DataToSend;
                DataToReceiveBuffer = DataToReceive;
                notification = callback;

                SPI_index = 0;

                SET_BIT(SPCR, SPIE);

                SPDR = DataToSendBuffer[SPI_index];
            }
        }
        else
            status = SPI_BUSY;
    }
    else
        status = SPI_NULLPTR;

    return status;
}

SPI_errorStatus SPI_enumSetCallback(void (*callback)(void))
{
    SPI_errorStatus status = SPI_OK;

    if (callback != NULL)
        notification = callback;
    else
        status = SPI_NULLPTR;

    return status;
}

void __vector_12 (void)	__attribute__((signal));
void __vector_12 (void)
{
    DataToReceiveBuffer[SPI_index] = SPDR;

    SPI_index++;

    if (SPI_index == SPI_bufferSize)
    {
        CLR_BIT(SPCR, SPIE);

        SPI_status = IDLE;

        if (notification != NULL)
            notification();
    }
    else
        SPDR = DataToSendBuffer[SPI_index];
}