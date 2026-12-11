/*
 * TWI_program.c
 *
 *  Created on: Dec 10, 2026
 *      Author: Hamdi
 */

#include "LIB/STD_TYPES.h"
#include "LIB/BIT_MATH.h"

#include "TWI_interface.h"
#include "TWI_private.h"
#include "TWI_config.h"

void TWI_voidInitMaster(uint8 address)
{
    #if (TWI_PRESCALER == TWI_PRESCALE_1) || (TWI_PRESCALER == TWI_PRESCALE_4) || (TWI_PRESCALER == TWI_PRESCALE_16) || (TWI_PRESCALER == TWI_PRESCALE_64)
        #if TWI_PRESCALER == TWI_PRESCALE_1
            TWSR &= TWSR_PRESCALER_PRESERVE_MASK;
        #elif TWI_PRESCALER == TWI_PRESCALE_4
            TWSR = (TWSR & TWSR_PRESCALER_PRESERVE_MASK) | (1 << TWPS0);
        #elif TWI_PRESCALER == TWI_PRESCALE_16
            TWSR = (TWSR & TWSR_PRESCALER_PRESERVE_MASK) | (1 << TWPS1);
        #elif TWI_PRESCALER == TWI_PRESCALE_64
            TWSR = (TWSR & TWSR_PRESCALER_PRESERVE_MASK) | (1 << TWPS1) | (1 << TWPS0);
        #endif

    TWBR = (uint8) (((F_CPU / SCL_FREQUENCY) - 16) / (2 * TWI_PRESCALER));
    
    #else
        #error "INVALID TWI PRESCALER!"
    #endif

    if (address != 0)
        TWAR = (address << 1);

    /* Enable TWI and ACK */
    TWCR = (1 << TWEA) | (1 << TWEN);
}

void TWI_voidInitSlave(uint8 address)
{
    TWAR = (address << 1);

    /* Enable TWI and ACK */
    TWCR = (1 << TWEA) | (1 << TWEN);
}

TWI_errorStatus TWI_enumSendStart(void)
{
    TWI_errorStatus status = TWI_OK;

    // Send START condition
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);

    uint32 timeoutCounter = 0;

    while ((GET_BIT(TWCR, TWINT) == 0) && (timeoutCounter < TWI_WAIT_TIMEOUT))
    {
        timeoutCounter++;
    }

    if (timeoutCounter >= TWI_WAIT_TIMEOUT)
    {
        status = TWI_TIMEOUT;
    }
    else if ((TWSR & TWSR_STATUS_MASK) != TWI_MT_START_ACK)
    {
        status = TWI_START_ERR;
    }

    return status;
}

TWI_errorStatus TWI_enumSendRepeatedStart(void)
{
    TWI_errorStatus status = TWI_OK;

    uint32 timeoutCounter = 0;

    /* Send Repeated START Condition */
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);

    while ((GET_BIT(TWCR, TWINT) == 0) && (timeoutCounter < TWI_WAIT_TIMEOUT))
    {
        timeoutCounter++;
    }

    if (timeoutCounter >= TWI_WAIT_TIMEOUT)
    {
        status = TWI_TIMEOUT;
    }
    else if ((TWSR & TWSR_STATUS_MASK) != TWI_MT_REP_START_ACK)
        status = TWI_REP_START_ERR;

    return status;
}

TWI_errorStatus TWI_enumSendSlaveAddressWrite(uint8 address)
{
    TWI_errorStatus status = TWI_OK;

    uint32 timeoutCounter = 0;

    /* Load SLA+W into TWDR */
    TWDR = (address << 1);

    /* Start Address Transmission */
    TWCR = (1 << TWINT) | (1 << TWEN);

    while ((GET_BIT(TWCR, TWINT) == 0) && (timeoutCounter < TWI_WAIT_TIMEOUT))
    {
        timeoutCounter++;
    }

    if (timeoutCounter >= TWI_WAIT_TIMEOUT)
    {
        status = TWI_TIMEOUT;
    }
    else if ((TWSR & TWSR_STATUS_MASK) != TWI_MT_SLA_W_ACK)
        status = TWI_SLAVE_ADD_WR_ERR;

    return status;
}

TWI_errorStatus TWI_enumSendSlaveAddressRead(uint8 address)
{
    TWI_errorStatus status = TWI_OK;

    uint32 timeoutCounter = 0;

    // Load SLA+R into TWDR
    TWDR = (address << 1) | 0x01;

    /* Start Address Transmission */
    TWCR = (1 << TWINT) | (1 << TWEN);

    while ((GET_BIT(TWCR, TWINT) == 0) && (timeoutCounter < TWI_WAIT_TIMEOUT))
    {
        timeoutCounter++;
    }

    if (timeoutCounter >= TWI_WAIT_TIMEOUT)
    {
        status = TWI_TIMEOUT;
    }
    else if ((TWSR & TWSR_STATUS_MASK) != TWI_MR_SLA_R_ACK)
        status = TWI_SLAVE_ADD_RD_ERR;

    return status;
}

TWI_errorStatus TWI_enumMasterWriteData(uint8 data)
{
    TWI_errorStatus status = TWI_OK;

    uint32 timeoutCounter = 0;

    TWDR = data;

    /* Start Data Transmission */
    TWCR = (1 << TWINT) | (1 << TWEN);

    while ((GET_BIT(TWCR, TWINT) == 0) && (timeoutCounter < TWI_WAIT_TIMEOUT))
    {
        timeoutCounter++;
    }

    if (timeoutCounter >= TWI_WAIT_TIMEOUT)
    {
        status = TWI_TIMEOUT;
    }
    else if ((TWSR & 0xF8) != TWI_MT_DATA_ACK)
        status = TWI_MSTR_WR_ERR;

    return status;
}

TWI_errorStatus TWI_enumMasterReadData(uint8 *data, uint8 ackStatus)
{
    TWI_errorStatus status = TWI_OK;

    uint32 timeoutCounter = 0;

    if (data != NULL)
    {
        if ((ackStatus == TWI_ACK) || (ackStatus == TWI_NACK))
        {
            if (ackStatus == TWI_ACK)
                TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
            else
                TWCR = (1 << TWINT) | (1 << TWEN);

            while ((GET_BIT(TWCR, TWINT) == 0) && (timeoutCounter < TWI_WAIT_TIMEOUT))
            {
                timeoutCounter++;
            }

            if (timeoutCounter >= TWI_WAIT_TIMEOUT)
            {
                status = TWI_TIMEOUT;
            }
            else if ((TWSR & TWSR_STATUS_MASK) != TWI_MR_DATA_ACK && ackStatus == TWI_ACK)
                status = TWI_MSTR_RD_ERR;
            else if ((TWSR & TWSR_STATUS_MASK) != TWI_MR_DATA_NACK && ackStatus == TWI_NACK)
                status = TWI_MSTR_RD_ERR;
            else
                *data = TWDR;
        }
        else
        {
            status = TWI_NOK;
        }
    }
    else
        status = TWI_NULLPTR;

    return status;
}

TWI_errorStatus TWI_enumSlaveWriteData(uint8 data)
{
    TWI_errorStatus status = TWI_OK;

    uint32 timeoutCounter = 0;

    TWDR = data;

    /* Start Data Transmission */
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);

    while ((GET_BIT(TWCR, TWINT) == 0) && (timeoutCounter < TWI_WAIT_TIMEOUT))
    {
        timeoutCounter++;
    }

    if (timeoutCounter >= TWI_WAIT_TIMEOUT)
    {
        status = TWI_TIMEOUT;
    }
    else if ((TWSR & TWSR_STATUS_MASK) != TWI_ST_DATA_ACK)
        status = TWI_SLAVE_WR_ERR;

    return status;
}

TWI_errorStatus TWI_enumSlaveReadData(uint8 *data)
{
    TWI_errorStatus status = TWI_OK;

    uint32 timeoutCounter = 0;

    if (data != NULL)
    {
        SET_BIT(TWCR, TWINT);
        
        while ((GET_BIT(TWCR, TWINT) == 0) && (timeoutCounter < TWI_WAIT_TIMEOUT))
        {
            timeoutCounter++;
        }

        if (timeoutCounter >= TWI_WAIT_TIMEOUT)
        {
            status = TWI_TIMEOUT;
        }
        else if ((TWSR & TWSR_STATUS_MASK) != TWI_SR_SLA_W_ACK)
            status = TWI_SLAVE_RD_ERR;
        else
        {
            timeoutCounter = 0;

            while ((GET_BIT(TWCR, TWINT) == 0) && (timeoutCounter < TWI_WAIT_TIMEOUT))
            {
                timeoutCounter++;
            }

            if (timeoutCounter >= TWI_WAIT_TIMEOUT)
            {
                status = TWI_TIMEOUT;
            }
            else if ((TWSR & TWSR_STATUS_MASK) != TWI_SR_DATA_ACK)
                status = TWI_SLAVE_RD_ERR;
            else
                *data = TWDR;
        }
    }
    else
        status = TWI_NULLPTR;

    return status;
}

void TWI_voidStop(void)
{
    /* Generate STOP Condition */
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}