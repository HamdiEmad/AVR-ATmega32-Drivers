/*
 * TWI_interface.h
 *
 *  Created on: Dec 10, 2026
 *      Author: Hamdi
 */

#ifndef MCAL_TWI_TWI_INTERFACE_H_
#define MCAL_TWI_TWI_INTERFACE_H_

#define TWI_ACK 0
#define TWI_NACK 1

#define TWI_PRESCALE_1 1
#define TWI_PRESCALE_4 4
#define TWI_PRESCALE_16 16
#define TWI_PRESCALE_64 64


typedef enum {
    TWI_OK,
    TWI_NOK,
    TWI_BUSY,
    TWI_TIMEOUT,
    TWI_NULLPTR,
    TWI_START_ERR,
    TWI_REP_START_ERR,
    TWI_SLAVE_ADD_WR_ERR,
    TWI_SLAVE_ADD_RD_ERR,
    TWI_MSTR_WR_ERR,
    TWI_MSTR_RD_ERR,
    TWI_SLAVE_WR_ERR,
    TWI_SLAVE_RD_ERR
} TWI_errorStatus;

void TWI_voidInitMaster(uint8 address);
void TWI_voidInitSlave(uint8 address);
TWI_errorStatus TWI_enumSendStart(void);
TWI_errorStatus TWI_enumSendRepeatedStart(void);
TWI_errorStatus TWI_enumSendSlaveAddressWrite(uint8 address);
TWI_errorStatus TWI_enumSendSlaveAddressRead(uint8 address);
TWI_errorStatus TWI_enumMasterWriteData(uint8 data);
TWI_errorStatus TWI_enumMasterReadData(uint8 *data, uint8 ackStatus);
TWI_errorStatus TWI_enumSlaveWriteData(uint8 data);
TWI_errorStatus TWI_enumSlaveReadData(uint8 *data);
void TWI_voidStop(void);

#endif /* MCAL_TWI_TWI_INTERFACE_H_ */