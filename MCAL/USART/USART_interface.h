/*
 * USART_interface.h
 *
 *  Created on: Nov 26, 2026
 *      Author: Hamdi
 */

#ifndef MCAL_USART_USART_INTERFACE_H_
#define MCAL_USART_USART_INTERFACE_H_

#define DISABLE 0
#define ENABLE 1

#define USART_CHARACTER_5 0
#define USART_CHARACTER_6 1
#define USART_CHARACTER_7 2
#define USART_CHARACTER_8 3
#define USART_CHARACTER_9 4

#define USART_SYNCHRONOUS_MODE 0
#define USART_ASYNCHRONOUS_MODE 1

#define USART_PARITY_DISABLED 0
#define USART_PARITY_ODD 1
#define USART_PARITY_EVEN 2

#define USART_STOP_BITS_1 0
#define USART_STOP_BITS_2 1

#define USART_RECEIVER_MODE 0
#define USART_TRANSMITTER_MODE 1
#define USART_TRANSCEIVER_MODE 2

#define USART_CLOCK_TRANSMIT_RISING_RECEIVE_FALLING 0
#define USART_CLOCK_TRANSMIT_FALLING_RECEIVE_RISING 1

#define USART_BAUD_2400 2400UL
#define USART_BAUD_4800 4800UL
#define USART_BAUD_9600 9600UL
#define USART_BAUD_14400 14400UL
#define USART_BAUD_19200 19200UL
#define USART_BAUD_28800 28800UL
#define USART_BAUD_38400 38400UL
#define USART_BAUD_57600 57600UL
#define USART_BAUD_76800 76800UL
#define USART_BAUD_115200 115200UL
#define USART_BAUD_230400 230400UL
#define USART_BAUD_250000 250000UL
#define USART_BAUD_500000 500000UL
#define USART_BAUD_1000000 1000000UL

#define IDLE 0
#define BUSY 1

#define USART_RXC 0
#define USART_UDRE 1
#define USART_TXC 2

typedef enum
{
    USART_OK,
    USART_NOK,
    USART_NULL_POINTER,
    USART_TIMEOUT,
    USART_BUSY
} USART_errorStatus;

void USART_voidInit(void);
USART_errorStatus USART_enumSendData(uint8 data);
USART_errorStatus USART_enumReceiveData(uint8 *data);
USART_errorStatus USART_enumSendStringSynch(const uint8 *string);
USART_errorStatus USART_enumSendStringAsynch(const uint8 *string, void (*callBack)(void));
USART_errorStatus USART_enumReceiveBufferSynch(uint8 *buff, uint32 buff_size);
USART_errorStatus USART_eunmReceiveBufferAsynch (uint8 *buff, uint32 buff_size, void (*callBack)(void));
USART_errorStatus USART_enumSetCallBack(void (*callBack)(void), uint8 usart_intID);

#endif /* MCAL_USART_USART_INTERFACE_H_ */
