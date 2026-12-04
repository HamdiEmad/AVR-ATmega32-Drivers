/*
 * SPI_interface.h
 *
 *  Created on: Dec 4, 2026
 *      Author: Hamdi
 */

#ifndef MCAL_SPI_SPI_INTERFACE_H_
#define MCAL_SPI_SPI_INTERFACE_H_

#define IDLE 0
#define BUSY 1

#define DISABLE 0
#define ENABLE 1

#define SPI_LSB_FIRST 0
#define SPI_MSB_FIRST 1

#define SPI_SLAVE 0
#define SPI_MASTER 1

#define SPI_LEADING_EDGE_RISING 0
#define SPI_LEADING_EDGE_FALLING 1

#define SPI_SAMPLE_LEADING_EDGE 0
#define SPI_SETUP_LEADING_EDGE 1

#define SPI_CLOCK_DIV_4 0
#define SPI_CLOCK_DIV_16 1
#define SPI_CLOCK_DIV_64 2
#define SPI_CLOCK_DIV_128 3
#define SPI_CLOCK_DIV_2 4
#define SPI_CLOCK_DIV_8 5
#define SPI_CLOCK_DIV_32 6

typedef enum
{
    SPI_OK,
    SPI_NOK,
    SPI_NULLPTR,
    SPI_BUSY,
    SPI_TIMEOUT,
    SPI_INVALID_BUFFER_SIZE
} SPI_errorStatus;

void SPI_voidInit(void);
SPI_errorStatus SPI_enumSendReceive(uint8 DataToSend, uint8 *DataToReceive);
SPI_errorStatus SPI_enumBufferTransceiveSynch(uint8 *DataToSend, uint8 *DataToReceive, uint32 bufferSize);
SPI_errorStatus SPI_enumBufferTransceiveAsynch(uint8 *DataToSend, uint8 *DataToReceive, uint32 bufferSize, void (*callback)(void));
SPI_errorStatus SPI_enumSetCallback(void (*callback)(void));

#endif /* MCAL_SPI_SPI_INTERFACE_H_ */
