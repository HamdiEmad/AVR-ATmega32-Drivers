/*
 * TWI_private.h
 *
 *  Created on: Dec 10, 2026
 *      Author: Hamdi
 */

#ifndef MCAL_TWI_TWI_PRIVATE_H_
#define MCAL_TWI_TWI_PRIVATE_H_

// TWBR Register
#define TWBR *((volatile uint8*)0x20)

// TWCR Register
#define TWCR *((volatile uint8*)0x56)

#define TWIE 0
#define TWEN 2
#define TWWC 3
#define TWSTO 4
#define TWSTA 5
#define TWEA 6
#define TWINT 7

// TWSR Register
#define TWSR *((volatile uint8*)0x21)

#define TWPS0 0
#define TWPS1 1
#define TWS3 3
#define TWS4 4
#define TWS5 5
#define TWS6 6
#define TWS7 7

// TWDR Register
#define TWDR *((volatile uint8*)0x23)

// TWAR Register
#define TWAR *((volatile uint8*)0x22)

#define TWGCE 0

/* Master Transmitter */
#define TWI_MT_START_ACK             0x08
#define TWI_MT_REP_START_ACK         0x10
#define TWI_MT_SLA_W_ACK             0x18
#define TWI_MT_SLA_W_NACK            0x20
#define TWI_MT_DATA_ACK              0x28
#define TWI_MT_DATA_NACK             0x30
#define TWI_MT_ARB_LOST              0x38

/* Master Receiver */
#define TWI_MR_SLA_R_ACK             0x40
#define TWI_MR_SLA_R_NACK            0x48
#define TWI_MR_DATA_ACK              0x50
#define TWI_MR_DATA_NACK             0x58

/* Slave Receiver */
#define TWI_SR_SLA_W_ACK             0x60
#define TWI_SR_ARB_LOST_SLA_W_ACK    0x68
#define TWI_SR_GCALL_ACK             0x70
#define TWI_SR_ARB_LOST_GCALL_ACK    0x78
#define TWI_SR_DATA_ACK              0x80
#define TWI_SR_DATA_NACK             0x88
#define TWI_SR_GCALL_DATA_ACK        0x90
#define TWI_SR_GCALL_DATA_NACK       0x98
#define TWI_SR_STOP_REP_START        0xA0

/* Slave Transmitter */
#define TWI_ST_SLA_R_ACK             0xA8
#define TWI_ST_ARB_LOST_SLA_R_ACK    0xB0
#define TWI_ST_DATA_ACK              0xB8
#define TWI_ST_DATA_NACK             0xC0
#define TWI_ST_LAST_DATA_ACK         0xC8

/* Miscellaneous */
#define TWI_BUS_ERROR                0x00
#define TWI_NO_STATE                 0xF8

/* TWSR Masks */
#define TWSR_STATUS_MASK              0xF8
#define TWSR_PRESCALER_PRESERVE_MASK  0xFC

/* TWAR Masks */
#define TWAR_ADDRESS_MASK             0xFE
#define TWAR_GENERAL_CALL_MASK        0x01

#endif /* MCAL_TWI_TWI_PRIVATE_H_ */
