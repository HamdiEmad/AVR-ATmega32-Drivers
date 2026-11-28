/*
 * USART_program.c
 *
 *  Created on: Nov 26, 2026
 *      Author: Hamdi
 */

#include "LIB/BIT_MATH.h"
#include "LIB/STD_TYPES.h"

#include "USART_interface.h"
#include "USART_private.h"
#include "USART_config.h"

static uint16 time_out = 10000;
static uint8 USART_state = IDLE;
static uint8 *USART_sendData = NULL;
static uint32 USART_index = 0;
static uint32 buffer_size = 0;
static uint8 *USART_receiveData = NULL;

static void (*callBacks[3])(void) = {NULL};

void USART_voidInit(void)
{
    // USART character size configuration
    SET_BIT(UCSRC, URSEL);
    #if USART_CHARACTER_SIZE == USART_CHARACTER_5
        CLR_BIT(UCSRC, UCSZ0);
        CLR_BIT(UCSRC, UCSZ1);
        CLR_BIT(UCSRB, UCSZ2);
    #elif USART_CHARACTER_SIZE == USART_CHARACTER_6
        SET_BIT(UCSRC, UCSZ0);
        CLR_BIT(UCSRC, UCSZ1);
        CLR_BIT(UCSRB, UCSZ2);
    #elif USART_CHARACTER_SIZE == USART_CHARACTER_7
        CLR_BIT(UCSRC, UCSZ0);
        SET_BIT(UCSRC, UCSZ1);
        CLR_BIT(UCSRB, UCSZ2);
    #elif USART_CHARACTER_SIZE == USART_CHARACTER_8
        SET_BIT(UCSRC, UCSZ0);
        SET_BIT(UCSRC, UCSZ1);
        CLR_BIT(UCSRB, UCSZ2);
    #elif USART_CHARACTER_SIZE == USART_CHARACTER_9
        SET_BIT(UCSRC, UCSZ0);
        SET_BIT(UCSRC, UCSZ1);
        SET_BIT(UCSRB, UCSZ2);
    #else
        #error "INVALID USART CHARACTER SIZE!"
    #endif

    // USART synch mode configuration
    #if USART_SYNCH_MODE == USART_SYNCHRONOUS_MODE
        SET_BIT(UCSRA, UMSEL);
        #if USART_SYNCH_CLOCK_POLARITY == USART_CLOCK_TRANSMIT_RISING_RECEIVE_FALLING
            CLR_BIT(UCSRC, UCPOL);
        #elif USART_SYNCH_CLOCK_POLARITY == USART_CLOCK_TRANSMIT_FALLING_RECEIVE_RISING
            SET_BIT(UCSRC, UCPOL);
        #else
            #error "INVALID USART CLOCK SYNCH!"
        #endif

    #elif USART_SYNCH_MODE == USART_ASYNCHRONOUS_MODE
        CLR_BIT(UCSRA, UMSEL);

        // USART double speed configuration
        #if USART_DOUBLE_SPEED == DISABLE
            CLR_BIT(UCSRA, U2X);
        #elif USART_DOUBLE_SPEED == ENABLE
            SET_BIT(UCSRA, U2X);
        #else
            #error "INVALID USART DOUBLE SPEED CONFIGURATION!"
        #endif
    #else
        #error "INVALID USART SYNCH MODE!"
    #endif

    // USART parity mode
    SET_BIT(UCSRC, URSEL);
    #if USART_PARITY_MODE == USART_PARITY_DISABLED
        CLR_BIT(UCSRC, UPM0);
        CLR_BIT(UCSRC, UPM1);
    #elif USART_PARITY_MODE == USART_PARITY_EVEN
        CLR_BIT(UCSRC, UPM0);
        SET_BIT(UCSRC, UPM1);
    #elif USART_PARITY_MODE == USART_PARITY_ODD
        SET_BIT(UCSRC, UPM0);
        SET_BIT(UCSRC, UPM1);
    #else
        #error "INVALID USART PARITY MODE!"
    #endif

    // USART stop bits
    SET_BIT(UCSRC, URSEL);
    #if USART_STOP_BITS == USART_STOP_BITS_1
        CLR_BIT(UCSRC, USBS);
    #elif USART_STOP_BITS == USART_STOP_BITS_2
        SET_BIT(UCSRC, USBS);
    #else
        #error "INVALID USART STOP BITS!"
    #endif

    // USART mode configuration
    #if USART_MODE == USART_RECEIVER_MODE
        SET_BIT(UCSRB, RXEN);
        CLR_BIT(UCSRB, TXEN);
    #elif USART_MODE == USART_TRANSMITTER_MODE
        CLR_BIT(UCSRB, RXEN);
        SET_BIT(UCSRB, TXEN);
    #elif USART_MODE == USART_TRANSCEIVER_MODE
        SET_BIT(UCSRB, RXEN);
        SET_BIT(UCSRB, TXEN);
    #else
        #error "INVALID USART MODE!"
    #endif

    // USART baud rate configuration
    CLR_BIT(UBRRH, UMSEL);
    #if (USART_BAUD_RATE == USART_BAUD_2400) || (USART_BAUD_RATE == USART_BAUD_4800) || (USART_BAUD_RATE == USART_BAUD_9600) || (USART_BAUD_RATE == USART_BAUD_14400) || (USART_BAUD_RATE == USART_BAUD_19200) || (USART_BAUD_RATE == USART_BAUD_28800) || (USART_BAUD_RATE == USART_BAUD_38400) || (USART_BAUD_RATE == USART_BAUD_57600) || (USART_BAUD_RATE == USART_BAUD_76800) || (USART_BAUD_RATE == USART_BAUD_115200) || (USART_BAUD_RATE == USART_BAUD_230400) || (USART_BAUD_RATE == USART_BAUD_250000) || (USART_BAUD_RATE == USART_BAUD_500000) || (USART_BAUD_RATE == USART_BAUD_1000000)
        #if ((F_CPU == 1000000UL) || (F_CPU == 2000000UL)) && ((USART_BAUD_RATE == USART_BAUD_500000) || (USART_BAUD_RATE == USART_BAUD_1000000))
            #error "INVALID BAUD RATE FOR 1MHZ/2MHZ CLOCK!"
        #else
            uint16 baud_rate = 0;
            #if USART_SYNCH_MODE == USART_SYNCHRONOUS_MODE
                baud_rate = (F_CPU / (2UL * USART_BAUD_RATE)) - 1;
            #elif USART_SYNCH_MODE == USART_ASYNCHRONOUS_MODE
                #if USART_DOUBLE_SPEED == DISABLE
                    baud_rate = (F_CPU / (16UL * USART_BAUD_RATE)) - 1;
                #elif USART_DOUBLE_SPEED == ENABLE
                    baud_rate = (F_CPU / (8UL * USART_BAUD_RATE)) - 1;
                #else
                    #error "INVALID USART DOUBLE SPEED CONFIGURATION!"
                #endif
            #endif
            UBRRL = (uint8)baud_rate;
            UBRRH = (uint8)(baud_rate >> 8);
        #endif
    #else
        #error "INVALID USART BAUD RATE!"
    #endif

    // USART interrupts enable
    #if USART_INTERRUPT_ENABLE == ENABLE
        #if USART_MODE == USART_RECEIVER_MODE
            SET_BIT(UCSRB, RXCIE);
        #elif USART_MODE == USART_TRANSMITTER_MODE
            SET_BIT(UCSRB, TXCIE);
        #elif USART_MODE == USART_TRANSCEIVER_MODE
            SET_BIT(UCSRB, RXCIE);
            SET_BIT(UCSRB, TXCIE);
        #endif

    #elif USART_INTERRUPT_ENABLE == DISABLE
        CLR_BIT(UCSRB, RXCIE);
        CLR_BIT(UCSRB, TXCIE);
        CLR_BIT(UCSRB, UDRIE);
    #else
        #error "INVALID USART INTERRUPT CONFIGURATION!"
    #endif
}

USART_errorStatus USART_enumSendData(uint8 data)
{
    USART_errorStatus status = USART_OK;

    #if (USART_MODE == USART_TRANSMITTER_MODE) || (USART_MODE == USART_TRANSCEIVER_MODE)
        uint16 timer = 0;
        if (USART_state == IDLE)
        {
            USART_state = BUSY;

            while ((GET_BIT(UCSRA, UDRE) == 0) && (timer != time_out))
                timer++;
            if (timer == time_out)
                status = USART_TIMEOUT;
            else
                UDR = data;

            USART_state = IDLE;
        }
        else
            status = USART_BUSY;
    #else
        #error "CAN'T SEND DATA IN NON-TRANSMITTER MODE!"
    #endif

    return status;
}

USART_errorStatus USART_enumReceiveData(uint8 *data)
{
    USART_errorStatus status = USART_OK;

    if (data != NULL)
    {
        if (USART_state == IDLE)
        {
            USART_state = BUSY;
            uint8 timer = 0;

            while ((GET_BIT(UCSRA, UDRE) == 0) && (timer != time_out))
                timer++;
            if (timer == time_out)
                status = USART_TIMEOUT;
            else
                *data = UDR;
            USART_state = IDLE;
        }
        else
            status = USART_BUSY;
    }
    else
        status = USART_NULL_POINTER;

    return status;
}

USART_errorStatus USART_enumSendStringSynch(const uint8 *string)
{
    USART_errorStatus status = USART_OK;
    
    if (string != NULL)
    {
        CLR_BIT(UCSRB, TXCIE);

        uint32 index = 0;

        while (string[index] != '\0')
        {
            if (USART_enumSendData(string[index++]))
                status = USART_NOK;
        }
    }
    else
        status = USART_NULL_POINTER;

    return status;
}

USART_errorStatus USART_enumSendStringAsynch(const uint8 *string, void (*callBack)(void))
{
    USART_errorStatus status = USART_OK;

    if ((string != NULL) && (callBack != NULL))
    {
        if (USART_state == IDLE)
        {
            USART_state = BUSY;

            USART_sendData = string;
            callBacks[USART_TXC] = callBack;

            USART_index = 0;

            UDR = USART_sendData[USART_index];

            SET_BIT(UCSRB, TXCIE);
        }
        else
            status = USART_BUSY;
    }
    else
        status = USART_NULL_POINTER;

    return status;
}

USART_errorStatus USART_enumReceiveBufferSynch(uint8 *buff, uint32 buff_size)
{
    USART_errorStatus status = USART_OK;

    if (buff != NULL)
    {
        uint32 index = 0;

        while (index < buff_size)
        {
            if (USART_enumReceiveData(&buff[index]))
                status = USART_NOK;
            index++;
        }
    }
    else
        status = USART_NULL_POINTER;

    return status;
}

USART_errorStatus USART_eunmReceiveBufferAsynch(uint8 *buff, uint32 buff_size, void (*callBack)(void))
{
    USART_errorStatus status = USART_OK;

    if ((buff != NULL) && (callBack != NULL))
    {
        if (USART_state == IDLE)
        {
            USART_state = BUSY;

            buffer_size = buff_size;
            USART_receiveData = buff;
            callBacks[USART_RXC] = callBack;

            USART_index = 0;

            SET_BIT(UCSRB, RXCIE);
        }
        else
            status = USART_BUSY;
    }
    else
        status = USART_NULL_POINTER;

    return status;
}

USART_errorStatus USART_enumSetCallBack(void (*callBack)(void), uint8 usart_intID)
{
    USART_errorStatus status = USART_OK;

    if (callBack != NULL)
    {
        if (usart_intID <= USART_TXC)
        {
            callBacks[usart_intID] = callBack;
        }
        else
            status = USART_NOK;
    }
    else
        status = USART_NULL_POINTER;

    return status;
}

// RX complete interrupt
void __vector_13(void) __attribute__((signal));
void __vector_13(void)
{
    USART_receiveData[USART_index] = UDR;

    USART_index++;

    if (USART_index == buffer_size)
    {
        USART_index = 0;

        USART_state = IDLE;

        callBacks[USART_RXC]();

        CLR_BIT(UCSRB, RXCIE);
    }
}

// Data register empty interrupt
void __vector_14(void) __attribute__((signal));
void __vector_14(void)
{
    if (callBacks[USART_UDRE] != NULL)
        callBacks[USART_UDRE]();
}

// TX complete interrupt
void __vector_15(void) __attribute__((signal));
void __vector_15(void)
{
     USART_index++;

     if (USART_sendData[USART_index] == '\0')
     {
         USART_index = 0;

         USART_state = IDLE;

         callBacks[USART_TXC]();

         CLR_BIT(UCSRB, TXCIE);
     }
     else
         UDR = USART_sendData[USART_index];
}
